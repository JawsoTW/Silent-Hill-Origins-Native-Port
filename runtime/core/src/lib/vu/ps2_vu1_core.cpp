#include <cstdlib>
#include "ps2_vu1_fast.h"
#include "runtime/ps2x_rounding_4700.h" // port 4700

void VU1Interpreter::addVfRead(InstructionUsage &usage, uint8_t reg, uint8_t lanes)
{
    if (lanes == 0u)
        return;
    for (uint32_t index = 0; index < usage.vfReadCount; ++index)
    {
        if (usage.vfRead[index].reg == reg)
        {
            usage.vfRead[index].lanes |= lanes;
            return;
        }
    }
    if (usage.vfReadCount < usage.vfRead.size())
        usage.vfRead[usage.vfReadCount++] = {reg, lanes};
}

void VU1Interpreter::addVfWrite(InstructionUsage &usage, uint8_t reg, uint8_t lanes)
{
    if (reg == 0u || lanes == 0u)
        return;
    if (usage.vfWrite.reg == 0u)
        usage.vfWrite = {reg, lanes};
    else if (usage.vfWrite.reg == reg)
        usage.vfWrite.lanes |= lanes;
}

uint8_t VU1Interpreter::vfReadLanes(const InstructionUsage &usage, uint8_t reg)
{
    for (uint32_t index = 0; index < usage.vfReadCount; ++index)
    {
        if (usage.vfRead[index].reg == reg)
            return usage.vfRead[index].lanes;
    }
    return 0u;
}

VU1Interpreter::VU1Interpreter(Unit unit)
    : m_unit(unit)
{
    reset();
}

void VU1Interpreter::resetScheduler()
{
    m_flagPipeline = {};
    m_fdiv = {};
    m_efu = {};
    m_storePipeline = {};
    m_vfWritePipeline = {};
    m_viWritePipeline = {};
    m_accWritePipeline = {};
    m_xgkick = {};
    m_vfReady = {};
    m_viReady = {};
    m_accReady = {};
    m_vfLatestWrite = {};
    m_viLatestWrite = {};
    m_accLatestWrite = {};
    m_nextWriteSequence = 0;
    m_efuResourceReady = 0;
    m_workingClip = m_state.clip;
    m_viBranchBackupValue = 0;
    m_viBranchBackupReg = 0;
    m_viBranchBackupValid = false;
    m_stopRequested = false;
    m_pendingHaltD = false;
    m_pendingHaltT = false;
}

void VU1Interpreter::reset()
{
    std::memset(&m_state, 0, sizeof(m_state));
    m_state.vf[0][3] = 1.0f;
    m_state.q = 1.0f;
    m_state.r = 0x3F800000u;
    m_cycle = 0;
    resetScheduler();
}

float VU1Interpreter::broadcast(const float *vf, uint8_t bc)
{
    return normalizeOperand(vf[bc & 3u]);
}

float VU1Interpreter::normalizeOperand(float value) const
{
    uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const uint32_t exponent = (bits >> 23) & 0xFFu;
    if (exponent == 0u)
    {
        bits &= 0x80000000u;
    }
    else if (exponent == 0xFFu)
    {
        bits = (bits & 0x80000000u) | 0x7F7FFFFFu;
    }
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

float VU1Interpreter::normalizeResult(float value, uint32_t &laneFlags) const
{
    uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    const uint32_t sign = bits & 0x80000000u;
    const uint32_t magnitude = bits & 0x7FFFFFFFu;
    const uint32_t exponent = (bits >> 23) & 0xFFu;

    laneFlags = sign != 0u ? 0x2u : 0u;
    if (magnitude == 0u)
    {
        laneFlags |= 0x1u;
    }
    else if (exponent == 0u)
    {
        laneFlags |= 0x5u;
        bits = sign;
    }
    else if (exponent == 0xFFu)
    {
        laneFlags |= 0x8u;
        bits = sign | 0x7F7FFFFFu;
    }

    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

uint32_t VU1Interpreter::microAddressMask() const
{
    return m_unit == Unit::VU1 ? 0x3FFFu : 0x0FFFu;
}

int32_t VU1Interpreter::readBranchVi(uint8_t reg) const
{
    if (reg == 0u)
        return 0;
    if (m_viBranchBackupValid &&
        m_viBranchBackupReg == reg)
    {
        return m_viBranchBackupValue;
    }
    return m_state.vi[reg];
}

void VU1Interpreter::recordViWriteForBranch(uint8_t reg, int32_t oldValue)
{
    if (reg == 0u)
        return;
    m_viBranchBackupValue = oldValue;
    m_viBranchBackupReg = reg;
    m_viBranchBackupValid = true;
}

// sho patch 4845: vf0 is wired to (0, 0, 0, 1) on the PS2: a write to it does nothing, also not for the other
// instruction of the same pair (real PS2 test 11-27, the game's collision code at VU0 0x5B0: Q = 0.5, vf0 unchanged).
// PS2X_4845_OFF=1: the old interpreter way (vf0 written, put back after the pair).
bool ps2xVuVf0Writable()
{
    static const bool s_writable = [] {
        const char *e = std::getenv("PS2X_4845_OFF");
        return e && e[0] == '1';
    }();
    return s_writable;
}

void VU1Interpreter::applyDest(float *dst, const float *result, uint8_t dest)
{
    if (dst == m_state.vf[0] && !ps2xVuVf0Writable())
        return;
    if (dest & 0x8u)
        dst[0] = result[0];
    if (dest & 0x4u)
        dst[1] = result[1];
    if (dest & 0x2u)
        dst[2] = result[2];
    if (dest & 0x1u)
        dst[3] = result[3];
}

void VU1Interpreter::applyDestAcc(const float *result, uint8_t dest)
{
    applyDest(m_state.acc, result, dest);
}

void VU1Interpreter::normalizeFmacResult(float *result, uint8_t dest,
                                         uint8_t laneFlags[4])
{
    for (uint32_t component = 0; component < 4u; ++component)
    {
        laneFlags[component] = 0u;
        if ((dest & laneForComponent(component)) == 0u)
            continue;

        long double exactResult = 0.0L;
        if (calculateFmacExactResult(component, exactResult))
        {
            laneFlags[component] = normalizeFmacExactResult(result[component], exactResult);
            continue;
        }

        uint32_t flags = 0u;
        result[component] = normalizeResult(result[component], flags);
        laneFlags[component] = static_cast<uint8_t>(flags);
    }
}

bool VU1Interpreter::calculateFmacExactResult(uint32_t component,
                                               long double &result) const
{
    const uint32_t upper = m_currentUpperInstruction;
    const uint8_t op = static_cast<uint8_t>(upper & 0x3Fu);
    const uint8_t special = op >= 0x3Cu
                                ? static_cast<uint8_t>((upper & 3u) | ((upper >> 4) & 0x7Cu))
                                : 0xFFu;
    const uint8_t fs = FS(upper);
    const uint8_t ft = FT(upper);

    const auto operand = [this](float value)
    {
        return static_cast<long double>(normalizeOperand(value));
    };
    const auto vs = [&](uint32_t lane)
    {
        return operand(m_state.vf[fs][lane]);
    };
    const auto vt = [&](uint32_t lane)
    {
        return operand(m_state.vf[ft][lane]);
    };
    const auto acc = [&](uint32_t lane)
    {
        return operand(m_state.acc[lane]);
    };

    const long double q = operand(m_state.q);
    const long double i = operand(m_state.i);

    if (op < 0x3Cu)
    {
        if (op <= 0x03u)
            result = vs(component) + vt(op & 3u);
        else if (op <= 0x07u)
            result = vs(component) - vt(op & 3u);
        else if (op <= 0x0Bu)
            result = acc(component) + vs(component) * vt(op & 3u);
        else if (op <= 0x0Fu)
            result = acc(component) - vs(component) * vt(op & 3u);
        else if (op >= 0x18u && op <= 0x1Bu)
            result = vs(component) * vt(op & 3u);
        else
        {
            switch (op)
            {
            case 0x1Cu:
                result = vs(component) * q;
                break;
            case 0x1Eu:
                result = vs(component) * i;
                break;
            case 0x20u:
                result = vs(component) + q;
                break;
            case 0x21u:
                result = acc(component) + vs(component) * q;
                break;
            case 0x22u:
                result = vs(component) + i;
                break;
            case 0x23u:
                result = acc(component) + vs(component) * i;
                break;
            case 0x24u:
                result = vs(component) - q;
                break;
            case 0x25u:
                result = acc(component) - vs(component) * q;
                break;
            case 0x26u:
                result = vs(component) - i;
                break;
            case 0x27u:
                result = acc(component) - vs(component) * i;
                break;
            case 0x28u:
                result = vs(component) + vt(component);
                break;
            case 0x29u:
                result = acc(component) + vs(component) * vt(component);
                break;
            case 0x2Au:
                result = vs(component) * vt(component);
                break;
            case 0x2Cu:
                result = vs(component) - vt(component);
                break;
            case 0x2Du:
                result = acc(component) - vs(component) * vt(component);
                break;
            case 0x2Eu:
            {
                static constexpr uint8_t left[4] = {1u, 2u, 0u, 3u};
                static constexpr uint8_t right[4] = {2u, 0u, 1u, 3u};
                result = component == 3u
                             ? 0.0L
                             : acc(component) - vs(left[component]) * vt(right[component]);
                break;
            }
            default:
                return false;
            }
        }
        return true;
    }

    if (special <= 0x03u)
        result = vs(component) + vt(special & 3u);
    else if (special <= 0x07u)
        result = vs(component) - vt(special & 3u);
    else if (special <= 0x0Bu)
        result = acc(component) + vs(component) * vt(special & 3u);
    else if (special <= 0x0Fu)
        result = acc(component) - vs(component) * vt(special & 3u);
    else if (special >= 0x18u && special <= 0x1Bu)
        result = vs(component) * vt(special & 3u);
    else
    {
        switch (special)
        {
        case 0x1Cu:
            result = vs(component) * q;
            break;
        case 0x1Eu:
            result = vs(component) * i;
            break;
        case 0x20u:
            result = vs(component) + q;
            break;
        case 0x21u:
            result = acc(component) + vs(component) * q;
            break;
        case 0x22u:
            result = vs(component) + i;
            break;
        case 0x23u:
            result = acc(component) + vs(component) * i;
            break;
        case 0x24u:
            result = vs(component) - q;
            break;
        case 0x25u:
            result = acc(component) - vs(component) * q;
            break;
        case 0x26u:
            result = vs(component) - i;
            break;
        case 0x27u:
            result = acc(component) - vs(component) * i;
            break;
        case 0x28u:
            result = vs(component) + vt(component);
            break;
        case 0x29u:
            result = acc(component) + vs(component) * vt(component);
            break;
        case 0x2Au:
            result = vs(component) * vt(component);
            break;
        case 0x2Cu:
            result = vs(component) - vt(component);
            break;
        case 0x2Du:
            result = acc(component) - vs(component) * vt(component);
            break;
        case 0x2Eu:
        {
            static constexpr uint8_t left[4] = {1u, 2u, 0u, 3u};
            static constexpr uint8_t right[4] = {2u, 0u, 1u, 3u};
            result = component == 3u
                         ? 0.0L
                         : vs(left[component]) * vt(right[component]);
            break;
        }
        default:
            return false;
        }
    }
    return true;
}

uint8_t VU1Interpreter::normalizeFmacExactResult(float &value,
                                                  long double exactResult) const
{
    const bool negative = std::signbit(exactResult);
    const long double magnitude = std::fabs(exactResult);
    const long double maximum = static_cast<long double>(std::numeric_limits<float>::max());
    const long double minimum = static_cast<long double>(std::numeric_limits<float>::min());
    uint8_t flags = negative ? 0x2u : 0u;

    uint32_t bits = negative ? 0x80000000u : 0u;
    if (magnitude == 0.0L)
    {
        flags |= 0x1u;
        std::memcpy(&value, &bits, sizeof(value));
    }
    else if (magnitude > maximum)
    {
        flags |= 0x8u;
        bits |= 0x7F7FFFFFu;
        std::memcpy(&value, &bits, sizeof(value));
    }
    else if (magnitude < minimum)
    {
        flags |= 0x5u;
        std::memcpy(&value, &bits, sizeof(value));
    }

    return flags;
}

uint32_t VU1Interpreter::calculateFmacProductSticky(uint8_t dest) const
{
    uint32_t extraSticky = 0u;
    const uint32_t upper = m_currentUpperInstruction;
    const uint8_t op = static_cast<uint8_t>(upper & 0x3Fu);
    const uint8_t special = op >= 0x3Cu ? static_cast<uint8_t>((upper & 3u) | ((upper >> 4) & 0x7Cu)) : 0xFFu;
    const bool productSum =
        (op >= 0x08u && op <= 0x0Fu) ||
        op == 0x21u || op == 0x23u || op == 0x25u || op == 0x27u ||
        op == 0x29u || op == 0x2Du || op == 0x2Eu ||
        (special >= 0x08u && special <= 0x0Fu) ||
        special == 0x21u || special == 0x23u || special == 0x25u ||
        special == 0x27u || special == 0x29u || special == 0x2Du;
    if (!productSum)
        return 0u;

    const uint8_t fs = FS(upper);
    const uint8_t ft = FT(upper);
    for (uint32_t component = 0; component < 4u; ++component)
    {
        if ((dest & laneForComponent(component)) == 0u)
            continue;
        static constexpr uint8_t crossLeft[4] = {1u, 2u, 0u, 3u};
        static constexpr uint8_t crossRight[4] = {2u, 0u, 1u, 3u};
        const uint8_t leftComponent = op == 0x2Eu ? crossLeft[component] : static_cast<uint8_t>(component);
        const float left = normalizeOperand(m_state.vf[fs][leftComponent]);
        float right = 0.0f;
        if ((op >= 0x08u && op <= 0x0Fu) || (special >= 0x08u && special <= 0x0Fu))
        {
            right = normalizeOperand(m_state.vf[ft][(op >= 0x08u && op <= 0x0Fu ? op : special) & 3u]);
        }
        else if (op == 0x21u || op == 0x25u || special == 0x21u || special == 0x25u)
        {
            right = normalizeOperand(m_state.q);
        }
        else if (op == 0x23u || op == 0x27u || special == 0x23u || special == 0x27u)
        {
            right = normalizeOperand(m_state.i);
        }
        else if (op == 0x2Eu)
        {
            right = normalizeOperand(m_state.vf[ft][crossRight[component]]);
        }
        else
        {
            right = normalizeOperand(m_state.vf[ft][component]);
        }

        float product = left * right;
        const long double exactProduct = static_cast<long double>(left) * static_cast<long double>(right);
        const uint8_t productFlags = normalizeFmacExactResult(product, exactProduct);
        // Product-sum instructions report Z/S/U/O from the add/subtract result
        // as current flags, while every product condition accumulates into the
        // corresponding sticky flag.
        extraSticky |= productFlags & 0xFu;
    }
    return extraSticky;
}

void VU1Interpreter::updateFmacFlags(const uint8_t laneFlags[4], uint8_t dest,
                                     uint32_t extraSticky)
{
    if (dest == 0u)
        return;

    uint32_t mac = 0u;
    uint32_t status = 0u;
    for (uint32_t component = 0; component < 4u; ++component)
    {
        const uint8_t lane = laneForComponent(component);
        if ((dest & lane) == 0u)
            continue;

        const uint32_t flags = laneFlags[component];
        if ((flags & 0x1u) != 0u)
            mac |= lane;
        if ((flags & 0x2u) != 0u)
            mac |= static_cast<uint32_t>(lane) << 4;
        if ((flags & 0x4u) != 0u)
            mac |= static_cast<uint32_t>(lane) << 8;
        if ((flags & 0x8u) != 0u)
            mac |= static_cast<uint32_t>(lane) << 12;
        status |= flags;
    }

    FlagPipelineEntry *entry = nullptr;
    for (FlagPipelineEntry &candidate : m_flagPipeline)
    {
        if (!candidate.valid)
        {
            entry = &candidate;
            break;
        }
    }
    if (!entry)
    {
        reportReservedInstruction(true, 0xFFFFFFFFu);
        return;
    }

    *entry = {};
    entry->valid = true;
    entry->issueCycle = m_cycle;
    entry->readyCycle = m_cycle + kFmacLatency;
    entry->mac = mac;
    entry->status = status;
    entry->extraSticky = extraSticky;
    entry->writesMac = true;
    entry->writesStatus = true;
}

void VU1Interpreter::applyFmacDest(float *dst, float *result, uint8_t dest)
{
    uint8_t laneFlags[4]{};
    normalizeFmacResult(result, dest, laneFlags);
    updateFmacFlags(laneFlags, dest, calculateFmacProductSticky(dest));
    applyDest(dst, result, dest);
}

void VU1Interpreter::applyFmacDestAcc(float *result, uint8_t dest)
{
    uint8_t laneFlags[4]{};
    normalizeFmacResult(result, dest, laneFlags);
    updateFmacFlags(laneFlags, dest, calculateFmacProductSticky(dest));
    applyDestAcc(result, dest);
}

void VU1Interpreter::queueFsset(uint16_t immediate)
{
    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (entry.valid && entry.issueCycle == m_cycle)
            entry.writesStatus = false;
    }

    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (!entry.valid)
        {
            entry = {};
            entry.valid = true;
            entry.issueCycle = m_cycle;
            entry.readyCycle = m_cycle + kFmacLatency;
            entry.status = static_cast<uint32_t>(immediate) & 0xFC0u;
            entry.writesSticky = true;
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFFEu);
}

void VU1Interpreter::queueClip(uint32_t clip)
{
    m_workingClip = ((m_workingClip << 6) | (clip & 0x3Fu)) & 0xFFFFFFu;
    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (!entry.valid)
        {
            entry = {};
            entry.valid = true;
            entry.issueCycle = m_cycle;
            entry.readyCycle = m_cycle + kFmacLatency;
            entry.clip = m_workingClip;
            entry.writesClip = true;
            return;
        }
    }
    reportReservedInstruction(true, 0xFFFFFFFDu);
}

void VU1Interpreter::queueFcset(uint32_t clip)
{
    m_workingClip = clip & 0xFFFFFFu;
    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (entry.valid && entry.issueCycle == m_cycle)
            entry.writesClip = false;
    }
    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (!entry.valid)
        {
            entry = {};
            entry.valid = true;
            entry.issueCycle = m_cycle;
            entry.readyCycle = m_cycle + kFmacLatency;
            entry.clip = m_workingClip;
            entry.writesClip = true;
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFFAu);
}

void VU1Interpreter::queueQ(float value, uint32_t latency, uint32_t statusDi)
{
    uint32_t ignoredFlags = 0u;
    value = normalizeResult(value, ignoredFlags);
    m_fdiv.valid = true;
    m_fdiv.readyCycle = m_cycle + latency;
    m_fdiv.value = value;
    m_fdiv.statusDi = statusDi & 0x30u;
}

void VU1Interpreter::queueP(float value, uint32_t latency)
{
    uint32_t ignoredFlags = 0u;
    value = normalizeResult(value, ignoredFlags);
    for (ScalarPipelineEntry &entry : m_efu)
    {
        if (!entry.valid)
        {
            entry.valid = true;
            entry.readyCycle = m_cycle + latency;
            entry.value = value;
            // EFU throughput is one cycle shorter than result visibility.
            m_efuResourceReady = m_cycle + (latency > 0u ? latency - 1u : 0u);
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFF9u);
}

void VU1Interpreter::queueStore(uint32_t address, const uint32_t words[4], uint8_t laneMask)
{
    for (PendingStore &store : m_storePipeline)
    {
        if (!store.valid)
        {
            store.valid = true;
            store.readyCycle = m_cycle + 1u;
            store.address = address;
            store.laneMask = laneMask;
            std::copy(words, words + 4, store.words.begin());
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFFCu);
}

void VU1Interpreter::queueVfWrite(uint8_t reg, uint8_t laneMask,
                                  const float value[4], uint32_t latency)
{
    if (reg == 0u || laneMask == 0u)
        return;
    for (PendingVfWrite &write : m_vfWritePipeline)
    {
        if (!write.valid)
        {
            write = {};
            write.valid = true;
            write.readyCycle = m_cycle + latency;
            write.sequence = ++m_nextWriteSequence;
            write.reg = reg;
            write.laneMask = laneMask;
            std::copy(value, value + 4, write.value.begin());
            for (uint32_t component = 0; component < 4u; ++component)
            {
                if ((laneMask & laneForComponent(component)) != 0u)
                    m_vfLatestWrite[reg][component] = write.sequence;
            }
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFF7u);
}

void VU1Interpreter::queueViWrite(uint8_t reg, int32_t value, uint32_t latency)
{
    if (reg == 0u)
        return;
    for (PendingViWrite &write : m_viWritePipeline)
    {
        if (!write.valid)
        {
            write = {};
            write.valid = true;
            write.readyCycle = m_cycle + latency;
            write.sequence = ++m_nextWriteSequence;
            write.reg = reg;
            write.value = value;
            m_viLatestWrite[reg] = write.sequence;
            return;
        }
    }
    reportReservedInstruction(false, 0xFFFFFFF6u);
}

void VU1Interpreter::queueAccWrite(uint8_t laneMask, const float value[4], uint32_t latency)
{
    if (laneMask == 0u)
        return;
    for (PendingAccWrite &write : m_accWritePipeline)
    {
        if (!write.valid)
        {
            write = {};
            write.valid = true;
            write.readyCycle = m_cycle + latency;
            write.sequence = ++m_nextWriteSequence;
            write.laneMask = laneMask;
            std::copy(value, value + 4, write.value.begin());
            for (uint32_t component = 0; component < 4u; ++component)
            {
                if ((laneMask & laneForComponent(component)) != 0u)
                    m_accLatestWrite[component] = write.sequence;
            }
            return;
        }
    }
    reportReservedInstruction(true, 0xFFFFFFF5u);
}

void VU1Interpreter::commitReadyPipelines()
{
    for (FlagPipelineEntry &entry : m_flagPipeline)
    {
        if (!entry.valid || entry.readyCycle > m_cycle)
            continue;

        if (entry.writesMac)
            m_state.mac = entry.mac;
        if (entry.writesStatus)
        {
            const uint32_t current = entry.status & 0xFu;
            m_state.status = (m_state.status & 0xFF0u) | current | ((current | entry.extraSticky) << 6);
        }
        if (entry.writesSticky)
        {
            m_state.status = (m_state.status & 0x03Fu) | (entry.status & 0xFC0u);
        }
        if (entry.writesClip)
            m_state.clip = entry.clip;
        entry = {};
    }

    if (m_fdiv.valid && m_fdiv.readyCycle <= m_cycle)
    {
        m_state.q = m_fdiv.value;
        const uint32_t currentDi = m_fdiv.statusDi & 0x30u;
        m_state.status = (m_state.status & 0xFCFu) | currentDi | (currentDi << 6);
        m_fdiv = {};
    }

    for (ScalarPipelineEntry &entry : m_efu)
    {
        if (entry.valid && entry.readyCycle <= m_cycle)
        {
            m_state.p = entry.value;
            entry = {};
        }
    }

    for (PendingStore &store : m_storePipeline)
    {
        if (!store.valid || store.readyCycle > m_cycle)
            continue;
        if (m_activeVuData && store.address + 16u <= m_activeVuDataSize)
        {
            uint32_t oldWords[4]{};
            std::memcpy(oldWords, m_activeVuData + store.address, sizeof(oldWords));
            for (uint32_t component = 0; component < 4u; ++component)
            {
                if ((store.laneMask & laneForComponent(component)) != 0u)
                    oldWords[component] = store.words[component];
            }
            std::memcpy(m_activeVuData + store.address, oldWords, sizeof(oldWords));
        }
        store = {};
    }

    for (PendingVfWrite &write : m_vfWritePipeline)
    {
        if (!write.valid || write.readyCycle > m_cycle)
            continue;
        for (uint32_t component = 0; component < 4u; ++component)
        {
            if ((write.laneMask & laneForComponent(component)) != 0u &&
                m_vfLatestWrite[write.reg][component] == write.sequence)
            {
                m_state.vf[write.reg][component] = write.value[component];
            }
        }
        write = {};
    }

    for (PendingViWrite &write : m_viWritePipeline)
    {
        if (!write.valid || write.readyCycle > m_cycle)
            continue;
        if (m_viLatestWrite[write.reg] == write.sequence)
            m_state.vi[write.reg] = static_cast<int16_t>(write.value);
        write = {};
    }

    for (PendingAccWrite &write : m_accWritePipeline)
    {
        if (!write.valid || write.readyCycle > m_cycle)
            continue;
        for (uint32_t component = 0; component < 4u; ++component)
        {
            if ((write.laneMask & laneForComponent(component)) != 0u &&
                m_accLatestWrite[component] == write.sequence)
            {
                m_state.acc[component] = write.value[component];
            }
        }
        write = {};
    }
}

void VU1Interpreter::progressXgkick()
{
    if (!m_xgkick.active || !m_activeVuData || m_activeVuDataSize == 0u)
        return;

    ++m_xgkick.cycleCredit;
    while (m_xgkick.active && m_xgkick.cycleCredit >= 2u)
    {
        m_xgkick.cycleCredit -= 2u;
        if (m_xgkick.copiedBytes > XgkickPipeline::kBufferSize - 16u)
        {
            reportReservedInstruction(false, 0xFFFFFFFBu);
            m_xgkick.active = false;
            return;
        }

        const uint32_t qwordOffset = m_xgkick.copiedBytes;
        for (uint32_t i = 0; i < 16u; ++i)
        {
            const uint32_t source = (m_xgkick.sourceAddress + m_xgkick.copiedBytes + i) % m_activeVuDataSize;
            m_xgkick.packet[m_xgkick.copiedBytes + i] = m_activeVuData[source];
        }
        m_xgkick.copiedBytes += 16u;

        if (m_xgkick.currentTagEnd == 0u)
        {
            uint64_t tagLo = 0;
            std::memcpy(&tagLo, m_xgkick.packet.data() + qwordOffset, sizeof(tagLo));
            const uint32_t nloop = static_cast<uint32_t>(tagLo & 0x7FFFu);
            const uint32_t format = static_cast<uint32_t>((tagLo >> 58) & 0x3u);
            uint32_t nreg = static_cast<uint32_t>((tagLo >> 60) & 0xFu);
            if (nreg == 0u)
                nreg = 16u;

            uint64_t tagBytes = 16u;
            if (format == 0u)
                tagBytes += static_cast<uint64_t>(nloop) * nreg * 16u;
            else if (format == 1u)
                tagBytes += ((static_cast<uint64_t>(nloop) * nreg + 1u) & ~1ull) * 8u;
            else if (format == 2u || format == 3u) // FLG=3 ("disabled" in the GS manual) behaves exactly like IMAGE: NLOOP qwords of image data.
                tagBytes += static_cast<uint64_t>(nloop) * 16u;
            else
            {
                reportReservedInstruction(false, 0xFFFFFFF8u);
                m_xgkick.active = false;
                return;
            }

            if (tagBytes > XgkickPipeline::kBufferSize - qwordOffset)
            {
                reportReservedInstruction(false, 0xFFFFFFFBu);
                m_xgkick.active = false;
                return;
            }
            m_xgkick.currentTagEnd = qwordOffset + static_cast<uint32_t>(tagBytes);
            m_xgkick.currentTagEop = ((tagLo >> 15) & 1u) != 0u;
            if (m_xgkick.currentTagEop)
                m_xgkick.totalBytes = m_xgkick.currentTagEnd;
        }

        if (m_xgkick.copiedBytes >= m_xgkick.currentTagEnd)
        {
            if (m_xgkick.currentTagEop)
                finishXgkick();
            else
            {
                // The next transferred qword is another GIFtag.
                m_xgkick.currentTagEnd = 0u;
                m_xgkick.currentTagEop = false;
            }
        }
    }
}

void VU1Interpreter::finishXgkick()
{
    if (!m_xgkick.active)
        return;

    if (m_activeMemory)
        m_activeMemory->submitGifPacket(GifPathId::Path1, m_xgkick.packet.data(), m_xgkick.totalBytes);
    else if (m_activeGs)
        m_activeGs->processGIFPacket(m_xgkick.packet.data(), m_xgkick.totalBytes);
    m_xgkick.active = false;
}

void VU1Interpreter::startXgkick(uint32_t qwordAddress)
{
    if (m_unit != Unit::VU1 || !m_activeVuData || m_activeVuDataSize < 16u)
        return;

    const uint32_t sourceAddress = (qwordAddress * 16u) % m_activeVuDataSize;
    m_xgkick = {};
    m_xgkick.active = true;
    m_xgkick.sourceAddress = sourceAddress;
    m_xgkick.cycleCredit = 1u; // XGKICK's issue cycle counts toward PATH1.
    m_xgkick.issueCycle = m_cycle;
}

void VU1Interpreter::advanceOneCycle()
{
    ++m_cycle;
    m_state.cycles = m_cycle;
    // LSU commits become visible at the cycle boundary before PATH1 consumes
    // its next qword from VU memory.
    commitReadyPipelines();
    progressXgkick();
}

void VU1Interpreter::advanceTo(uint64_t targetCycle)
{
    while (m_cycle < targetCycle)
        advanceOneCycle();
}

bool VU1Interpreter::pipelinesPending() const
{
    if (m_fdiv.valid || m_xgkick.active)
        return true;
    for (const ScalarPipelineEntry &entry : m_efu)
        if (entry.valid)
            return true;
    for (const FlagPipelineEntry &entry : m_flagPipeline)
        if (entry.valid)
            return true;
    for (const PendingStore &store : m_storePipeline)
        if (store.valid)
            return true;
    for (const PendingVfWrite &write : m_vfWritePipeline)
        if (write.valid)
            return true;
    for (const PendingViWrite &write : m_viWritePipeline)
        if (write.valid)
            return true;
    for (const PendingAccWrite &write : m_accWritePipeline)
        if (write.valid)
            return true;
    return false;
}

void VU1Interpreter::flushPipelines()
{
    while (pipelinesPending())
        advanceOneCycle();
}

uint64_t VU1Interpreter::calculatePairReadyCycle(const DecodedInstructionPair &decoded) const
{
    uint64_t ready = m_cycle;
    const InstructionUsage *usages[2] = {
        &decoded.upperUsage,
        &decoded.lowerUsage};
    for (const InstructionUsage *usage : usages)
    {
        if (!usage)
            continue;
        for (uint32_t index = 0; index < usage->vfReadCount; ++index)
        {
            const VfAccess &access = usage->vfRead[index];
            for (uint32_t component = 0; component < 4u; ++component)
            {
                if ((access.lanes & laneForComponent(component)) != 0u)
                    ready = std::max(ready, m_vfReady[access.reg][component]);
            }
        }
        for (uint32_t reg = 1; reg < m_viReady.size(); ++reg)
        {
            if ((usage->viRead & (1u << reg)) != 0u)
                ready = std::max(ready, m_viReady[reg]);
        }
        for (uint32_t component = 0; component < 4u; ++component)
        {
            if ((usage->accRead & laneForComponent(component)) != 0u)
                ready = std::max(ready, m_accReady[component]);
        }
    }

    if (decoded.lowerUsage.pipeline == PipelineFdiv && m_fdiv.valid)
        ready = std::max(ready, m_fdiv.readyCycle);
    if (decoded.lowerUsage.pipeline == PipelineEfu)
        ready = std::max(ready, m_efuResourceReady);
    if (decoded.lowerUsage.waitQ && m_fdiv.valid)
        ready = std::max(ready, m_fdiv.readyCycle);
    if (decoded.lowerUsage.waitP)
    {
        for (const ScalarPipelineEntry &entry : m_efu)
            if (entry.valid)
                ready = std::max(ready, entry.readyCycle);
    }
    if (decoded.lowerUsage.pipeline == PipelineXgkick && m_xgkick.active)
        ready = std::max(ready, m_cycle + 1u);
    return ready;
}

void VU1Interpreter::markPairWrites(const DecodedInstructionPair &decoded)
{
    const VfAccess lowerWrite = decoded.lowerUsage.vfWrite;
    if (lowerWrite.reg != 0u &&
        decoded.suppressedLowerVf != lowerWrite.reg)
    {
        const uint32_t latency = decoded.lowerUsage.vfLatency != 0u
                                     ? decoded.lowerUsage.vfLatency
                                     : decoded.lowerUsage.latency;
        for (uint32_t component = 0; component < 4u; ++component)
        {
            if ((lowerWrite.lanes & laneForComponent(component)) != 0u)
                m_vfReady[lowerWrite.reg][component] = m_cycle + latency;
        }
    }

    const VfAccess upperWrite = decoded.upperUsage.vfWrite;
    if (upperWrite.reg != 0u)
    {
        const uint32_t latency = decoded.upperUsage.vfLatency != 0u
                                     ? decoded.upperUsage.vfLatency
                                     : decoded.upperUsage.latency;
        for (uint32_t component = 0; component < 4u; ++component)
        {
            if ((upperWrite.lanes & laneForComponent(component)) != 0u)
                m_vfReady[upperWrite.reg][component] = m_cycle + latency;
        }
    }

    for (uint32_t reg = 1; reg < m_viReady.size(); ++reg)
    {
        if ((decoded.lowerUsage.viWrite & (1u << reg)) != 0u)
            m_viReady[reg] = m_cycle + (decoded.lowerUsage.viLatency != 0u ? decoded.lowerUsage.viLatency : decoded.lowerUsage.latency);
    }
    for (uint32_t component = 0; component < 4u; ++component)
    {
        if ((decoded.upperUsage.accWrite & laneForComponent(component)) != 0u)
            m_accReady[component] = m_cycle + kAccForwardLatency;
    }
}

VU1Interpreter::InstructionUsage VU1Interpreter::decodeUpperUsage(uint32_t upper) const
{
    InstructionUsage usage;
    usage.pipeline = PipelineFmac;
    usage.latency = kFmacLatency;

    const uint8_t op = static_cast<uint8_t>(upper & 0x3Fu);
    const uint8_t dest = DEST(upper);
    const uint8_t fs = FS(upper);
    const uint8_t ft = FT(upper);
    const uint8_t fd = FD(upper);

    if (op <= 0x2Fu)
    {
        addVfRead(usage, fs, dest);
        addVfWrite(usage, fd, dest);
        if (op <= 0x1Bu)
            addVfRead(usage, ft, laneForComponent(op & 3u));
        else if (op >= 0x28u)
            addVfRead(usage, ft, op == 0x2Eu ? 0xEu : dest);
        if (op == 0x08u || op == 0x09u || op == 0x0Au || op == 0x0Bu ||
            op == 0x0Cu || op == 0x0Du || op == 0x0Eu || op == 0x0Fu ||
            op == 0x21u || op == 0x23u || op == 0x25u || op == 0x27u ||
            op == 0x29u || op == 0x2Du || op == 0x2Eu)
        {
            usage.accRead = dest;
        }
        return usage;
    }

    if (op >= 0x3Cu)
    {
        const uint8_t special = static_cast<uint8_t>((upper & 3u) | ((upper >> 4) & 0x7Cu));
        const bool writesAcc =
            special <= 0x0Fu ||
            (special >= 0x18u && special <= 0x1Cu) ||
            special == 0x1Eu ||
            (special >= 0x20u && special <= 0x2Au) ||
            (special >= 0x2Cu && special <= 0x2Eu);
        if (writesAcc)
        {
            addVfRead(usage, fs, dest);
            if (special <= 0x1Bu)
                addVfRead(usage, ft, laneForComponent(special & 3u));
            else if ((special >= 0x28u && special <= 0x2Eu))
                addVfRead(usage, ft, special == 0x2Eu ? 0xEu : dest);
            usage.accWrite = dest;
            if ((special >= 0x08u && special <= 0x0Fu) ||
                special == 0x21u || special == 0x23u || special == 0x25u ||
                special == 0x27u || special == 0x29u || special == 0x2Du)
            {
                usage.accRead = dest;
            }
        }
        else if (special >= 0x10u && special <= 0x17u)
        {
            addVfRead(usage, fs, dest);
            addVfWrite(usage, ft, dest);
        }
        else if (special == 0x1Du)
        {
            addVfRead(usage, fs, dest);
            addVfWrite(usage, ft, dest);
        }
        else if (special == 0x1Fu)
        {
            addVfRead(usage, fs, 0xEu);
            addVfRead(usage, ft, 0x1u);
            usage.writesClip = true;
        }
        else if (special != 0x2Fu && special != 0x30u)
        {
            usage.reserved = true;
        }
        return usage;
    }

    usage.reserved = true;
    return usage;
}

VU1Interpreter::InstructionUsage VU1Interpreter::decodeLowerUsage(uint32_t lower) const
{
    InstructionUsage usage;
    if (lower == 0u || lower == 0x8000033Cu)
        return usage;

    const uint8_t opHi = static_cast<uint8_t>((lower >> 25) & 0x7Fu);
    const uint8_t vfT = FT(lower);
    const uint8_t vfS = FS(lower);
    const uint8_t viT = VIT(lower);
    const uint8_t viS = VIS(lower);
    const uint8_t viD = VID(lower);
    const uint8_t dest = DEST(lower);
    auto readVi = [&](uint8_t reg)
    {
        if (reg != 0u)
            usage.viRead |= static_cast<uint16_t>(1u << reg);
    };
    auto writeVi = [&](uint8_t reg)
    {
        if (reg != 0u)
            usage.viWrite |= static_cast<uint16_t>(1u << reg);
    };

    switch (opHi)
    {
    case 0x00:
        usage.pipeline = PipelineLsu;
        usage.latency = 4u;
        readVi(viS);
        addVfWrite(usage, vfT, dest);
        return usage;
    case 0x01:
        usage.pipeline = PipelineLsu;
        usage.latency = 1u;
        readVi(viT);
        addVfRead(usage, vfS, dest);
        return usage;
    case 0x04:
        usage.pipeline = PipelineLsu;
        usage.latency = 4u;
        readVi(viS);
        writeVi(viT);
        return usage;
    case 0x05:
        usage.pipeline = PipelineLsu;
        usage.latency = 1u;
        readVi(viS);
        readVi(viT);
        return usage;
    case 0x08:
    case 0x09:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.delaysNextBranchRead = true;
        readVi(viS);
        writeVi(viT);
        return usage;
    case 0x10:
    case 0x12:
    case 0x13:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.readsClip = true;
        writeVi(1u);
        return usage;
    case 0x11:
        usage.pipeline = PipelineFmac;
        usage.latency = kFmacLatency;
        usage.writesClip = true;
        return usage;
    case 0x14:
    case 0x16:
    case 0x17:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        writeVi(viT);
        return usage;
    case 0x15:
        usage.pipeline = PipelineFmac;
        usage.latency = kFmacLatency;
        return usage;
    case 0x18:
    case 0x1A:
    case 0x1B:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        readVi(viS);
        writeVi(viT);
        return usage;
    case 0x1C:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.readsClip = true;
        writeVi(viT);
        return usage;
    case 0x20:
        usage.pipeline = PipelineBranch;
        return usage;
    case 0x21:
        usage.pipeline = PipelineBranch;
        usage.latency = 1u;
        writeVi(viT);
        return usage;
    case 0x24:
        usage.pipeline = PipelineBranch;
        readVi(viS);
        return usage;
    case 0x25:
        usage.pipeline = PipelineBranch;
        usage.latency = 1u;
        readVi(viS);
        writeVi(viT);
        return usage;
    case 0x28:
    case 0x29:
        usage.pipeline = PipelineBranch;
        readVi(viS);
        readVi(viT);
        return usage;
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
        usage.pipeline = PipelineBranch;
        readVi(viS);
        return usage;
    case 0x40:
        break;
    default:
        usage.reserved = true;
        return usage;
    }

    const uint8_t direct = static_cast<uint8_t>(lower & 0x3Fu);
    if (direct == 0x30u || direct == 0x31u || direct == 0x34u || direct == 0x35u)
    {
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.delaysNextBranchRead = true;
        readVi(viS);
        readVi(viT);
        writeVi(viD);
        return usage;
    }
    if (direct == 0x32u)
    {
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.delaysNextBranchRead = true;
        readVi(viS);
        writeVi(viT);
        return usage;
    }
    if (direct < 0x3Cu)
    {
        usage.reserved = true;
        return usage;
    }

    const uint8_t special = static_cast<uint8_t>((lower & 3u) | ((lower >> 4) & 0x7Cu));
    switch (special)
    {
    case 0x30:
    case 0x31:
        usage.pipeline = PipelineFmac;
        usage.latency = 4u;
        addVfRead(usage, vfS, special == 0x31u ? 0xFu : dest);
        addVfWrite(usage, vfT, dest);
        break;
    case 0x34:
    case 0x36:
        usage.pipeline = PipelineLsu;
        usage.latency = 4u;
        usage.viLatency = 1u;
        usage.delaysNextBranchRead = true;
        readVi(viS);
        writeVi(viS);
        addVfWrite(usage, vfT, dest);
        break;
    case 0x35:
    case 0x37:
        usage.pipeline = PipelineLsu;
        usage.latency = 1u;
        usage.delaysNextBranchRead = true;
        readVi(viT);
        writeVi(viT);
        addVfRead(usage, vfS, dest);
        break;
    case 0x38:
        usage.pipeline = PipelineFdiv;
        usage.latency = 7u;
        addVfRead(usage, vfS, laneForComponent((lower >> 21) & 3u));
        addVfRead(usage, vfT, laneForComponent((lower >> 23) & 3u));
        break;
    case 0x39:
        usage.pipeline = PipelineFdiv;
        usage.latency = 7u;
        addVfRead(usage, vfT, laneForComponent((lower >> 23) & 3u));
        break;
    case 0x3A:
        usage.pipeline = PipelineFdiv;
        usage.latency = 13u;
        addVfRead(usage, vfS, laneForComponent((lower >> 21) & 3u));
        addVfRead(usage, vfT, laneForComponent((lower >> 23) & 3u));
        break;
    case 0x3B:
        usage.pipeline = PipelineFdiv;
        usage.waitQ = true;
        break;
    case 0x3C:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        usage.delaysNextBranchRead = true;
        addVfRead(usage, vfS, laneForComponent((lower >> 21) & 3u));
        writeVi(viT);
        break;
    case 0x3D:
        usage.pipeline = PipelineFmac;
        usage.latency = 4u;
        readVi(viS);
        addVfWrite(usage, vfT, dest);
        break;
    case 0x3E:
        usage.pipeline = PipelineLsu;
        usage.latency = 4u;
        readVi(viS);
        writeVi(viT);
        break;
    case 0x3F:
        usage.pipeline = PipelineLsu;
        usage.latency = 1u;
        readVi(viS);
        readVi(viT);
        break;
    case 0x40:
    case 0x41:
        usage.pipeline = PipelineFmac;
        usage.latency = 4u;
        addVfWrite(usage, vfT, dest);
        break;
    case 0x42:
    case 0x43:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        addVfRead(usage, vfS, laneForComponent((lower >> 21) & 3u));
        break;
    case 0x64:
        if (m_unit == Unit::VU0)
        {
            usage.reserved = true;
            break;
        }
        usage.pipeline = PipelineFmac;
        usage.latency = 4u;
        addVfWrite(usage, vfT, dest);
        break;
    case 0x68:
    case 0x69:
        usage.pipeline = PipelineIalu;
        usage.latency = 1u;
        writeVi(viT);
        break;
    case 0x6C:
        if (m_unit == Unit::VU0)
        {
            usage.reserved = true;
            break;
        }
        usage.pipeline = PipelineXgkick;
        usage.latency = 2u;
        readVi(viS);
        break;
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7C:
    case 0x7D:
        if (m_unit == Unit::VU0)
        {
            usage.reserved = true;
            break;
        }
        usage.pipeline = PipelineEfu;
        switch (special)
        {
        case 0x70:
            usage.latency = 11u;
            break;
        case 0x71:
        case 0x72:
        case 0x77:
            usage.latency = 18u;
            break;
        case 0x73:
            usage.latency = 24u;
            break;
        case 0x74:
        case 0x75:
        case 0x7C:
            usage.latency = 54u;
            break;
        case 0x76:
        case 0x78:
        case 0x7A:
            usage.latency = 12u;
            break;
        case 0x79:
            usage.latency = 29u;
            break;
        case 0x7D:
            usage.latency = 44u;
            break;
        default:
            break;
        }
        if (special >= 0x70u && special <= 0x73u)
            addVfRead(usage, vfS, 0xEu);
        else if (special == 0x74u)
            addVfRead(usage, vfS, 0xCu);
        else if (special == 0x75u)
            addVfRead(usage, vfS, 0xAu);
        else if (special == 0x76u)
            addVfRead(usage, vfS, 0xFu);
        else
            addVfRead(usage, vfS, laneForComponent((lower >> 21) & 3u));
        break;
    case 0x7B:
        if (m_unit == Unit::VU0)
        {
            usage.reserved = true;
            break;
        }
        usage.pipeline = PipelineEfu;
        usage.waitP = true;
        break;
    default:
        usage.reserved = true;
        break;
    }
    return usage;
}

VU1Interpreter::DecodedInstructionPair VU1Interpreter::decodeInstructionPair(const uint8_t *vuCode, uint32_t pc) const
{
    DecodedInstructionPair decoded;
    std::memcpy(&decoded.lower, vuCode + pc, sizeof(decoded.lower));
    std::memcpy(&decoded.upper, vuCode + pc + sizeof(decoded.lower), sizeof(decoded.upper));
    decoded.iBit = (decoded.upper & 0x80000000u) != 0u;
    decoded.eBit = (decoded.upper & 0x40000000u) != 0u;
    decoded.mBit = (decoded.upper & 0x20000000u) != 0u;
    decoded.dBit = (decoded.upper & 0x10000000u) != 0u;
    decoded.tBit = (decoded.upper & 0x08000000u) != 0u;
    decoded.upperUsage = decodeUpperUsage(decoded.upper);
    if (!decoded.iBit)
        decoded.lowerUsage = decodeLowerUsage(decoded.lower);

    const uint8_t upperWriteReg = decoded.upperUsage.vfWrite.reg;
    if (upperWriteReg != 0u && (vfReadLanes(decoded.lowerUsage, upperWriteReg) != 0u || decoded.lowerUsage.vfWrite.reg == upperWriteReg))
    {
        decoded.upperVfShadowReg = upperWriteReg;
        if (decoded.lowerUsage.vfWrite.reg == upperWriteReg)
            decoded.suppressedLowerVf = upperWriteReg;
    }
    return decoded;
}

void VU1Interpreter::rebuildDecodedCodeCache(const uint8_t *vuCode, uint32_t codeSize,
                                             const PS2Memory *memory, uint64_t generation)
{
    const uint32_t pairCount = std::min<uint32_t>(codeSize / 8u, kMaxDecodedPairs);
    for (uint32_t i = 0; i < pairCount; ++i)
        m_decodedCodeCache[i] = decodeInstructionPair(vuCode, i * 8u);

    m_cachedVuCode = vuCode;
    m_cachedMemory = memory;
    m_cachedCodeSize = codeSize;
    m_cachedCodeGeneration = generation;
    m_decodedCodeCacheValid = true;
}

VU1Interpreter::DecodedInstructionPair VU1Interpreter::getDecodedInstructionPairForPc(
    const uint8_t *vuCode, uint32_t codeSize, PS2Memory *memory, uint32_t pc)
{
    if ((pc & 7u) != 0u)
        return decodeInstructionPair(vuCode, pc);

    const bool trackedVu1Code = memory != nullptr &&
                                ((m_unit == Unit::VU1 && vuCode == memory->getVU1Code()) ||
                                 (m_unit == Unit::VU0 && vuCode == memory->getVU0Code()));
    if (!trackedVu1Code)
        return decodeInstructionPair(vuCode, pc);

    const uint64_t generation = m_unit == Unit::VU1 ? memory->getVU1CodeGeneration() : memory->getVU0CodeGeneration();
    if (!m_decodedCodeCacheValid ||
        m_cachedVuCode != vuCode ||
        m_cachedMemory != memory ||
        m_cachedCodeSize != codeSize ||
        m_cachedCodeGeneration != generation)
    {
        rebuildDecodedCodeCache(vuCode, codeSize, memory, generation);
    }
    const uint32_t pairIndex = pc / 8u;
    if (pairIndex >= kMaxDecodedPairs)
        return decodeInstructionPair(vuCode, pc);
    return m_decodedCodeCache[pairIndex];
}

void VU1Interpreter::reportReservedInstruction(bool upper, uint32_t instruction)
{
    RUNTIME_ERROR(
        "[VU" << (m_unit == Unit::VU1 ? "1" : "0")
              << " reserved " << (upper ? "upper" : "lower")
              << "] cycle=" << m_cycle
              << " pc=0x" << std::hex << m_state.pc
              << " instruction=0x" << instruction
              << std::dec << '\n');
    m_stopRequested = true;
}

void VU1Interpreter::execute(uint8_t *vuCode, uint32_t codeSize,
                             uint8_t *vuData, uint32_t dataSize,
                             GS &gs, PS2Memory *memory,
                             uint32_t startPC, uint32_t top, uint32_t itop,
                             uint32_t maxCycles)
{
    resetScheduler();
    m_state.pc = startPC & microAddressMask();
    m_state.ebit = false;
    m_state.haltAfterDelaySlot = false;
    m_state.stoppedByD = false;
    m_state.stoppedByT = false;
    m_state.top = top;
    m_state.itop = itop;
    m_state.branchPending = false;
    m_state.branchTarget = 0;
    m_state.branchDelay = 0;
    m_state.vf[0][0] = 0.0f;
    m_state.vf[0][1] = 0.0f;
    m_state.vf[0][2] = 0.0f;
    m_state.vf[0][3] = 1.0f;
    run(vuCode, codeSize, vuData, dataSize, gs, memory, maxCycles);
}

void VU1Interpreter::resume(uint8_t *vuCode, uint32_t codeSize,
                            uint8_t *vuData, uint32_t dataSize,
                            GS &gs, PS2Memory *memory,
                            uint32_t top, uint32_t itop, uint32_t maxCycles)
{
    m_state.top = top;
    m_state.itop = itop;
    m_state.stoppedByD = false;
    m_state.stoppedByT = false;
    run(vuCode, codeSize, vuData, dataSize, gs, memory, maxCycles);
}

// ============================================================================
// VU1 fast path (sho patch 0019)
//
// The interpreter above steps the VU one cycle at a time: every cycle it scans every pipeline slot for
// results that are due, and every instruction goes through generic usage tables and a queued write. That
// costs about 0.6 ms per RenderWare batch, or several hundred ms per game frame.
//
// This runs the same programs with the same observable behaviour, much faster:
//   - each instruction pair is decoded once (per VU1 code upload) into a compact form;
//   - VF/VI/ACC results are written at once. The hardware interlocks: an instruction that reads a register
//     waits until the result is there, so it always sees the new value; only the stall (the cycle count)
//     depends on the latency, and that's still tracked per register lane, as the interpreter does;
//   - what programs can see change over time is kept pipelined, lazily: MAC/status/clip flags (4 cycles), Q
//     (DIV/SQRT/RSQRT), P (EFU), and PATH1 (XGKICK copies a quadword every 2 cycles while the program runs on);
//     they're brought up to date only when something reads them;
//   - the exact-result check (a long double recomputation of every FMAC lane, for flags and for clamping) is
//     only done when the float result is zero, denormal or overflowed; for every other result the flags
//     follow from the float result itself.
// Timing rules (latencies, stalls, flag visibility, branch reads, XGKICK pacing) are the interpreter's.
// PS2X_VU1_INTERPRETER=1 uses the interpreter instead.
// ============================================================================
std::atomic<uint64_t> g_ps2xStatVu1Compiled{0}; // [perf]: VU1 pairs run compiled / the general way
// sho patch 0132: the fast path's cycle count for a program also covers its last XGKICK transfer, as the
// interpreter's does (tools/recomp/vu1bench/vu1verify: then every count matches). Off unless PS2X_VU1_KICK_CYCLES=1
// or vu1_kick_cycles=1 in sho_pc.ini (ps2_runtime.cpp sets it); nothing in the runtime reads the count yet.
std::atomic<bool> g_ps2xVu1KickCycles{[]
                                      {
                                          const char *e = std::getenv("PS2X_VU1_KICK_CYCLES");
                                          return e && e[0] && e[0] != '0';
                                      }()};
std::atomic<uint64_t> g_ps2xStatVu1Other{0};
std::atomic<uint64_t> g_ps2xStatVu1BlockPairs{0}; // [perf]: VU1 pairs run in compiled blocks (patch 0048)
namespace vu1fast
{
    template <typename Src, typename F>
    VU_INLINE void forEachRead(const Pair &p, F &&f)
    {
        if constexpr (std::is_same_v<Src, DynPair>)
        {
            for (uint32_t k = 0; k < p.nRead; ++k)
                f(p.readIdx[k]);
        }
        else
            [&]<size_t... K>(std::index_sequence<K...>) { (f(Src::p.readIdx[K]), ...); }(std::make_index_sequence<Src::p.nRead>{});
    }
    template <typename Src, typename F>
    VU_INLINE void forEachWrite(const Pair &p, F &&f)
    {
        if constexpr (std::is_same_v<Src, DynPair>)
        {
            for (uint32_t k = 0; k < p.nWrite; ++k)
                f(p.writeIdx[k], p.writeLat[k]);
        }
        else
            [&]<size_t... K>(std::index_sequence<K...>) { (f(Src::p.writeIdx[K], Src::p.writeLat[K]), ...); }(std::make_index_sequence<Src::p.nWrite>{});
    }

    // one instruction pair, all of it: stalls, both halves, results, timing, control flow. Compiled pairs call
    // this with their Pair as a compile-time constant, so everything that only depends on the instruction folds.
    template <typename Src>
    VU_INLINE int step(Ctx &c, VU1State &st, const Pair &p, uint32_t codeSize, uint64_t limit)
    {
        // ---- stall until the operands (and the unit) are ready
        uint64_t ready = c.cyc;
        forEachRead<Src>(p, [&](uint8_t idx) { ready = std::max(ready, c.ready[idx]); });
        const Usage &lo = p.lo;
        if ((lo.pipe == PFdiv || lo.waitQ) && c.fdivPending && c.fdivReady > ready)
            ready = c.fdivReady;
        if (lo.pipe == PEfu)
            ready = std::max(ready, c.efuResourceReady);
        if (lo.waitP)
            for (int k = 0; k < 2; ++k)
                if (c.efuValid[k])
                    ready = std::max(ready, c.efuReady[k]);
        if (lo.pipe == PXgkick && c.kickActive)
        {
            // the next transfer starts the cycle this one ends
            const uint64_t f = kickFinishCycle(c);
            if (f > c.cyc)
                ready = std::max(ready, f);
        }
        c.cyc = ready;
        if (c.cyc > limit)
        {
            c.stop = true;
            return 2;
        }

        // ---- execute the pair
        UpperOut uo;
        if (p.upperReadsQ)
            sync(c, c.cyc);
        if (p.uSimd == 1)
            execUpperFast(c, p, uo);
        else if (p.uSimd == 3)
            execMinMax(c, p, uo);
        else if (p.uSimd != 2)
            execUpper(c, p.upper, uo);
        LowerOut lw;
        if (p.iBit)
        {
            float imm;
            std::memcpy(&imm, &p.lower, 4);
            st.i = nop_(imm);
        }
        else
            execLower(c, p.lower, lw);

        // ---- results, written at once (see the top). The lower op read the registers as they were.
        if (uo.target == 1 && uo.reg != 0u)
        {
            float *d = st.vf[uo.reg];
            if (uo.dest & 8u) d[0] = uo.res[0];
            if (uo.dest & 4u) d[1] = uo.res[1];
            if (uo.dest & 2u) d[2] = uo.res[2];
            if (uo.dest & 1u) d[3] = uo.res[3];
        }
        else if (uo.target == 2)
        {
            if (uo.dest & 8u) st.acc[0] = uo.res[0];
            if (uo.dest & 4u) st.acc[1] = uo.res[1];
            if (uo.dest & 2u) st.acc[2] = uo.res[2];
            if (uo.dest & 1u) st.acc[3] = uo.res[3];
        }
        if (lw.vfReg != 0u && !(p.lowerWriteSuppressed && lw.vfReg == p.shadowReg))
        {
            float *d = st.vf[lw.vfReg];
            if (lw.vfDest & 8u) d[0] = lw.vf[0];
            if (lw.vfDest & 4u) d[1] = lw.vf[1];
            if (lw.vfDest & 2u) d[2] = lw.vf[2];
            if (lw.vfDest & 1u) d[3] = lw.vf[3];
        }
        c.backupValid = false;
        if (lw.viReg > 0)
        {
            const int32_t old = st.vi[lw.viReg];
            st.vi[lw.viReg] = static_cast<int16_t>(lw.viValue);
            if (lo.delaysBranch)
            {
                c.backupValid = true;
                c.backupReg = static_cast<uint8_t>(lw.viReg);
                c.backupValue = old;
            }
        }

        // ---- when the results can be used
        forEachWrite<Src>(p, [&](uint8_t idx, uint8_t lat) { c.ready[idx] = c.cyc + lat; });

        // ---- control flow, as the interpreter's run loop
        uint32_t nextPc = st.pc + 8u;
        if (nextPc >= codeSize)
            nextPc = 0u;
        st.pc = nextPc;
        if (st.branchPending)
        {
            if (st.branchDelay == 0u)
            {
                st.pc = st.branchTarget & 0x3FFFu;
                st.branchPending = false;
            }
            else
                --st.branchDelay;
        }
        int result = 0;
        if (st.ebit)
            result = 1;
        else if (p.eBit)
            st.ebit = true;
        ++c.cyc;
        return result;
    }

    template <uint32_t L, uint32_t U>
    int stepCompiled(Ctx &c, VU1State &st, uint32_t codeSize, uint64_t limit)
    {
        return step<ConstPair<L, U>>(c, st, ConstPair<L, U>::p, codeSize, limit);
    }
    struct CompiledPair
    {
        uint32_t lower, upper;
        StepFn fn;
    };
    const CompiledPair kCompiledPairs[] = {
#define VU1_PAIR(lower, upper) {lower, upper, &stepCompiled<lower, upper>},
#if __has_include("ps2_vu1_compiled_pairs.inc")
#include "ps2_vu1_compiled_pairs.inc" // written by sho-decomp's apply_patches.py from vu1_compiled_pairs.txt
#endif
#undef VU1_PAIR
        {0u, 0u, nullptr}};
    StepFn lookupCompiled(uint32_t lower, uint32_t upper)
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_VU1_COMPILED");
            return !(e && e[0] == '0');
        }();
        static const std::unordered_map<uint64_t, StepFn> table = []
        {
            std::unordered_map<uint64_t, StepFn> m;
            for (const CompiledPair &e : kCompiledPairs)
                if (e.fn)
                    m.emplace((static_cast<uint64_t>(e.upper) << 32) | e.lower, e.fn);
            return m;
        }();
        if (!on)
            return nullptr;
        const auto it = table.find((static_cast<uint64_t>(upper) << 32) | lower);
        return it == table.end() ? nullptr : it->second;
    }

    // ---- blocks (sho patch 0048)
    // A VU1 run starts with nothing in flight (see run()), so the timing of everything it does is fixed by the
    // path it takes: the stalls only depend on what is still in flight from the instructions before. A block is
    // the run of pairs up to and including a branch's delay slot; its "signature" is what is in flight when it
    // starts (results not yet usable, pending MAC/clip flags, Q, P, the branch-read VI backup), counted from the
    // block's first cycle. Same block + same signature = same cycle for every pair, so it can be compiled with
    // all of its timing worked out (ps2_vu1_blocks.inc, from the blocks PS2X_VU1_RECORD=1 writes to
    // vu1_blocks.txt).
    inline bool isBranchOp(uint32_t lower)
    {
        const uint8_t op = (lower >> 25) & 0x7Fu;
        return op == 0x20u || op == 0x21u || op == 0x24u || op == 0x25u || op == 0x28u || op == 0x29u || (op >= 0x2Cu && op <= 0x2Fu);
    }
    using Sig = std::vector<uint32_t>;
    // what is in flight at c.cyc, relative to it. Brings due flags/Q/P in first (unobservable: reads come later).
    const Sig &scanSig(Ctx &c)
    {
        sync(c, c.cyc);
        static thread_local Sig s;
        s.clear();
        for (uint32_t i = 0; i < 148u; ++i)
            if (c.ready[i] > c.cyc)
                s.push_back((i << 16) | static_cast<uint32_t>(std::min<uint64_t>(c.ready[i] - c.cyc, 0xFFFFu)));
        for (uint32_t k = 0; k < c.flagCount; ++k)
        {
            const FlagEntry &e = c.flags[(c.flagHead + k) & 63u];
            const uint32_t bits = (e.writesMac ? 1u : 0u) | (e.writesClip ? 2u : 0u);
            if (bits)
                s.push_back(0x10000000u | (static_cast<uint32_t>(e.ready - c.cyc) << 8) | bits);
        }
        if (c.fdivPending)
            s.push_back(0x20000000u | static_cast<uint32_t>(c.fdivReady - c.cyc));
        for (uint32_t k = 0; k < 2u; ++k)
            if (c.efuValid[k])
                s.push_back(0x30000000u | (k << 16) | static_cast<uint32_t>(c.efuReady[k] - c.cyc));
        if (c.efuResourceReady > c.cyc)
            s.push_back(0x40000000u | static_cast<uint32_t>(c.efuResourceReady - c.cyc));
        if (c.backupValid)
            s.push_back(0x50000000u | c.backupReg);
        if (c.st->branchPending)
            s.push_back(0x60000000u | c.st->branchDelay);
        if (c.st->ebit)
            s.push_back(0x70000000u);
        return s;
    }
    struct SigHash
    {
        size_t operator()(const Sig &s) const
        {
            uint64_t h = 1469598103934665603ull;
            for (uint32_t w : s)
                h = (h ^ w) * 1099511628211ull;
            return static_cast<size_t>(h);
        }
    };

    // 0: don't record blocks; 1: record all of them (PS2X_VU1_RECORD=1); 2: the ones that ran uncompiled (default)
    int recording()
    {
        static const int mode = []
        {
            const char *e = std::getenv("PS2X_VU1_RECORD");
            if (!e || !e[0])
                return 2;
            return e[0] == '0' ? 0 : e[0] == '1' ? 1 : 2;
        }();
        return mode;
    }
    struct BlockRec
    {
        std::vector<std::array<uint32_t, 4>> pairs; // pc, cycle (from the block's first), lower, upper
        int32_t exitSig = -1;
        uint32_t exitOff = 0;
        bool ends = false; // the program ends after this block
        uint64_t count = 0;
        bool inconsistent = false;
    };
    struct Recorder
    {
        std::mutex mutex;
        std::unordered_map<Sig, uint32_t, SigHash> sigIds;
        std::vector<Sig> sigs;
        std::map<std::pair<uint64_t, uint64_t>, BlockRec> blocks;
        uint32_t sigId(const Sig &s)
        {
            auto it = sigIds.find(s);
            if (it != sigIds.end())
                return it->second;
            sigs.push_back(s);
            return sigIds[s] = static_cast<uint32_t>(sigs.size() - 1u);
        }
        uint64_t sinceDump = 0;
        bool changed = false;
        void dump(const char *path)
        {
            std::lock_guard<std::mutex> lock(mutex);
            sinceDump = 0;
            if (!changed)
                return;
            changed = false;
            FILE *f = std::fopen(path, "w");
            if (!f)
                return;
            std::fprintf(f, "# VU1 blocks (sho patch 0048): S id words.. / B pc sig exitSig exitOff count inconsistent ends pairs(pc:cycle:lower:upper)..\n");
            for (size_t i = 0; i < sigs.size(); ++i)
            {
                std::fprintf(f, "S %zu", i);
                for (uint32_t w : sigs[i])
                    std::fprintf(f, " %08x", w);
                std::fprintf(f, "\n");
            }
            for (auto &[key, b] : blocks)
            {
                std::fprintf(f, "B %04x %u %d %u %llu %d %d", static_cast<uint32_t>(key.first >> 32), static_cast<uint32_t>(key.first),
                             b.exitSig, b.exitOff, static_cast<unsigned long long>(b.count), b.inconsistent ? 1 : 0, b.ends ? 1 : 0);
                for (auto &p : b.pairs)
                    std::fprintf(f, " %04x:%u:%08x:%08x", p[0], p[1], p[2], p[3]);
                std::fprintf(f, "\n");
            }
            std::fclose(f);
        }
    };
    Recorder &recorder()
    {
        static Recorder *r = []
        {
            Recorder *rec = new Recorder;
            std::atexit([] { recorder().dump("vu1_blocks.txt"); });
            return rec;
        }();
        return *r;
    }
    // recording the blocks that run uncompiled: a pc's first few runs are enough (the counts start over when
    // the code there changes)
    // (the game swaps microcode in and out ~40 times a frame, so this goes by the code, not just the pc)
    thread_local std::unordered_map<uint64_t, uint32_t> t_recLimit;
    inline bool recWanted(const uint8_t *code, uint32_t pc)
    {
        uint64_t w;
        std::memcpy(&w, code + (pc & 0x3FF8u), 8);
        uint32_t &n = t_recLimit[(w * 0x9E3779B97F4A7C15ull) ^ (pc & 0x3FF8u)];
        return n < 64u && ++n != 0u;
    }
    // one block as it runs (recording)
    struct RecBlock
    {
        bool active = false, dirty = false;
        uint32_t pc = 0, sig = 0;
        uint64_t base = 0;
        std::vector<std::array<uint32_t, 4>> pairs;
    };
    void recBegin(Ctx &c, RecBlock &rb)
    {
        Recorder &r = recorder();
        const Sig &s = scanSig(c);
        std::lock_guard<std::mutex> lock(r.mutex);
        rb.active = true;
        rb.dirty = false;
        rb.pc = c.st->pc;
        rb.sig = r.sigId(s);
        rb.base = c.cyc;
        rb.pairs.clear();
    }
    void recEnd(Ctx &c, RecBlock &rb, bool programEnded)
    {
        if (!rb.active)
            return;
        rb.active = false;
        Recorder &r = recorder();
        const Sig &s = scanSig(c);
        std::lock_guard<std::mutex> lock(r.mutex);
        if (rb.dirty)
            return;
        const int32_t exitSig = static_cast<int32_t>(r.sigId(s));
        const uint32_t exitOff = static_cast<uint32_t>(c.cyc - rb.base);
        uint64_t codeHash = 1469598103934665603ull; // blocks at one pc can be different code (MPG uploads)
        for (auto &p : rb.pairs)
            codeHash = (((codeHash ^ p[0]) * 1099511628211ull ^ p[2]) * 1099511628211ull ^ p[3]) * 1099511628211ull;
        BlockRec &b = r.blocks[{(static_cast<uint64_t>(rb.pc) << 32) | rb.sig, codeHash}];
        if (b.count == 0u)
        {
            b.pairs = rb.pairs;
            b.exitSig = exitSig;
            b.exitOff = exitOff;
            b.ends = programEnded;
            r.changed = true;
        }
        else if (!b.inconsistent && (b.pairs != rb.pairs || b.exitSig != exitSig || b.exitOff != exitOff || b.ends != programEnded))
        {
            b.inconsistent = true;
            r.changed = true;
        }
        ++b.count;
        // written out now and then too, not only when the game exits (a crash would lose them)
        if (++r.sinceDump >= 2000000u && r.changed)
        {
            r.sinceDump = 0;
            r.mutex.unlock();
            r.dump("vu1_blocks.txt");
            r.mutex.lock();
        }
    }
    void ps2xVu1DumpBlocks(const char *path) { recorder().dump(path); }

#if __has_include("ps2_vu1_blocks.inc")
#include "ps2_vu1_blocks.inc" // written by sho-decomp's apply_patches.py from vu1_blocks.txt
#endif
#ifdef VU1_BLOCKS_COMPILED
    bool blocksEnabled()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_VU1_BLOCKS");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // which compiled blocks match VU1 code memory (checked again after every upload)
    struct BlockValidity
    {
        uint64_t generation = ~0ull;
        bool valid[kVu1BlockCount > 0 ? kVu1BlockCount : 1]{};
    };
    thread_local BlockValidity t_blockValid;
    void validateBlocks(BlockValidity &v, const uint8_t *code)
    {
        for (uint32_t b = 0; b < kVu1BlockCount; ++b)
        {
            bool ok = true;
            for (uint32_t k = kVu1BlockCodeOffs[b]; ok && k < kVu1BlockCodeOffs[b + 1]; ++k)
            {
                uint32_t lo, up;
                const uint32_t pc = kVu1BlockCode[k * 3];
                std::memcpy(&lo, code + pc, 4);
                std::memcpy(&up, code + pc + 4, 4);
                ok = lo == kVu1BlockCode[k * 3 + 1] && up == kVu1BlockCode[k * 3 + 2];
            }
            v.valid[b] = ok;
        }
        // PS2X_VU1_BLOCK_RANGE=a-b: only blocks a..b run compiled (for finding a block that goes wrong)
        static const std::pair<uint32_t, uint32_t> range = []
        {
            std::pair<uint32_t, uint32_t> r{0u, ~0u};
            if (const char *e = std::getenv("PS2X_VU1_BLOCK_RANGE"))
                std::sscanf(e, "%u-%u", &r.first, &r.second);
            return r;
        }();
        for (uint32_t b = 0; b < kVu1BlockCount; ++b)
            if (b < range.first || b > range.second)
                v.valid[b] = false;
    }
    int lookupSig(const Sig &s)
    {
        static const std::unordered_map<Sig, int, SigHash> table = []
        {
            std::unordered_map<Sig, int, SigHash> m;
            for (uint32_t i = 0; i < kVu1SigCount; ++i)
                m.emplace(Sig(kVu1SigWords + kVu1SigOffs[i], kVu1SigWords + kVu1SigOffs[i + 1]), static_cast<int>(i));
            return m;
        }();
        const auto it = table.find(s);
        return it == table.end() ? -1 : it->second;
    }
#endif

    uint64_t run(VU1State &st, uint8_t *code, uint32_t codeSize, uint8_t *data, uint32_t dataSize, GS &gs, PS2Memory *memory,
                 uint64_t maxCycles)
    {
        Cache &cache = t_cache;
        // The decoded pairs belong to one code memory: VU0's microprograms (VCALLMS) run through this
        // core too, and the game swaps VU0 images (RenderWare's frustum-test code and another) with
        // VIF0 MPG uploads, so VU0 code is checked against VU0's own generation, not VU1's.
        const uint64_t gen = !memory ? ~1ull
                             : code == memory->getVU0Code() ? (memory->getVU0CodeGeneration() | (1ull << 63))
                                                            : memory->getVU1CodeGeneration();
        if (cache.code != code || cache.generation != gen || !memory)
        {
            for (Pair &p : cache.pairs)
                p.decoded = false;
            cache.code = code;
            cache.generation = gen;
        }

        Ctx &c = t_ctx;
        c.st = &st;
        c.mem = data;
        c.memSize = dataSize;
        c.gs = &gs;
        c.memory = memory;
        c.cyc = 0;
        std::memset(c.ready, 0, sizeof(c.ready));
        c.flagHead = c.flagCount = 0;
        c.fdivPending = false;
        c.efuValid[0] = c.efuValid[1] = false;
        c.efuResourceReady = 0;
        c.workingClip = st.clip;
        c.kickActive = false;
        c.backupValid = false;
        c.stop = false;

        const uint64_t limit = maxCycles * 64u; // runaway guard only; RenderWare batches end far sooner
        bool ended = false;
        // recording blocks (patch 0048): PS2X_VU1_RECORD=1 records every block (and runs none compiled); otherwise
        // the blocks the general executor runs while compiled blocks are on (the ones not compiled yet) are
        // recorded, for the next build (PS2X_VU1_RECORD=0: neither)
        const bool isVu1 = memory && code == memory->getVU1Code();
        const bool recAll = isVu1 && recording() == 1;
        static thread_local RecBlock rb;
        rb.active = false;
        bool prevBranch = false;
        if (recAll)
            recBegin(c, rb);
        if (isVu1)
        {
            static std::once_flag s_said;
            std::call_once(s_said, [&]
                           {
#ifdef VU1_BLOCKS_COMPILED
                               std::fprintf(stderr, "[VU1] %u compiled blocks in this build%s\n", kVu1BlockCount,
                                            blocksEnabled() ? "" : " (off: PS2X_VU1_BLOCKS=0)");
#else
                               std::fprintf(stderr, "[VU1] no compiled blocks in this build (ps2_vu1_blocks.inc missing)\n");
#endif
                           });
        }
#ifdef VU1_BLOCKS_COMPILED
        Vu1Probe *const probe = t_vu1Probe; // sho patch 0131 (null but in the VU1 check)
        if (probe)
            probe->current = nullptr;
        const bool useBlocks = isVu1 && !recAll && blocksEnabled() && kVu1BlockCount > 0 && !(probe && probe->mode == 2);
        const bool recMissing = useBlocks && recording() == 2;
        if (useBlocks && t_blockValid.generation != gen)
        {
            validateBlocks(t_blockValid, code);
            t_blockValid.generation = gen;
        }
#else
        const bool useBlocks = false, recMissing = isVu1 && recording() == 2;
        Vu1Probe *const probe = t_vu1Probe; // sho patch 0131
        if (probe)
            probe->current = nullptr;
#endif
        bool atBoundary = true;
        while (!ended && !c.stop)
        {
            if (atBoundary && (useBlocks || recMissing))
            {
                atBoundary = false;
                int r = 2;
                const uint32_t entryPc = st.pc;
                int sid = -1, why = 1; // (sho patch 0131: why no block ran, for the VU1 check)
#ifdef VU1_BLOCKS_COMPILED
                if (useBlocks && ((kVu1BlockPcs[(st.pc & 0x3FF8u) >> 6] >> ((st.pc >> 3) & 7u)) & 1u))
                {
                    sid = lookupSig(scanSig(c));
                    r = sid >= 0 ? vu1CompiledRun(c, st, static_cast<uint32_t>(sid), t_blockValid.valid) : 2;
                    why = sid >= 0 ? 3 : 2;
                }
#endif
                if (probe && useBlocks)
                {
                    if (r == 2)
                    {
                        auto &e = probe->fallbacks[(static_cast<uint64_t>(entryPc) << 4) | static_cast<uint64_t>(why)];
                        ++e.first;
                        probe->current = &e;
                    }
                    else
                    {
                        probe->blocksRun.emplace_back(entryPc, sid);
                        probe->current = nullptr;
                    }
                }
                if (r == 1)
                {
                    ended = true;
                    break;
                }
                prevBranch = r == 4; // left before an XGKICK in a delay slot: the block ends after it
                if (recMissing && (r == 0 || r == 2) && recWanted(code, st.pc))
                    recBegin(c, rb); // the general executor runs this block
                continue;
            }
            if (st.pc + 8u > codeSize)
                break;
            const Pair &cached = cache.pairs[(st.pc & 0x3FFFu) / 8u];
            const Pair &p = cached.decoded ? cached : decode(cache, code, st.pc);
            if (p.up.reserved || p.lo.reserved)
            {
                c.stop = true;
                break;
            }

            const uint32_t pc = st.pc;
            if (rb.active && !p.iBit && ((p.lower >> 25) & 0x7Fu) == 0x40u && (((p.lower & 3u) | ((p.lower >> 4) & 0x7Cu)) == 0x6Cu) && c.kickActive)
                rb.dirty = true; // an XGKICK that may wait for the last one: its timing isn't fixed
            const int r = p.fn ? p.fn(c, st, codeSize, limit) : step<DynPair>(c, st, p, codeSize, limit);
            ++(p.fn ? c.compiledPairs : c.otherPairs);
            if (probe && probe->current)
                ++probe->current->second;
            if (rb.active)
                rb.pairs.push_back({pc, static_cast<uint32_t>(c.cyc - 1u - rb.base), p.lower, p.upper});
            const bool branch = !p.iBit && isBranchOp(p.lower);
            if (r == 1)
                ended = true;
            else if (r == 2)
                break;
            else if (prevBranch)
            {
                // a block ends after a delay slot
                if (rb.active)
                    recEnd(c, rb, false);
                if (recAll)
                    recBegin(c, rb);
                atBoundary = true;
            }
            prevBranch = branch;
        }
        if (rb.active)
        {
            if (ended)
                recEnd(c, rb, true);
            else
                rb.active = false;
        }

        g_ps2xStatVu1Compiled.fetch_add(c.compiledPairs, std::memory_order_relaxed);
        g_ps2xStatVu1Other.fetch_add(c.otherPairs, std::memory_order_relaxed);
        c.compiledPairs = c.otherPairs = 0;
        // ---- the end: let everything in flight finish
        sync(c, UINT64_MAX);
        uint64_t kickEnd = 0; // sho patch 0132
        if (c.kickActive)
        {
            if (g_ps2xVu1KickCycles.load(std::memory_order_relaxed))
                kickEnd = kickFinishCycle(c);
            kickUpTo(c, UINT64_MAX);
        }
        uint64_t end = std::max(c.cyc, kickEnd);
        for (uint64_t r : c.ready)
            end = std::max(end, r);
        st.ebit = false;
        st.haltAfterDelaySlot = false;
        return end;
    }
}

void VU1Interpreter::run(uint8_t *vuCode, uint32_t codeSize,
                         uint8_t *vuData, uint32_t dataSize,
                         GS &gs, PS2Memory *memory, uint32_t maxCycles)
{
    const ps2x4700::VuRun vuRun; // port 4700: the GS called from in here keeps the VU's rounding
    m_activeVuData = vuData;
    m_activeVuDataSize = dataSize;
    m_activeGs = &gs;
    m_activeMemory = memory;

    const int previousRoundingMode = std::fegetround();
    const bool useVuRounding = std::fesetround(FE_TOWARDZERO) == 0;
    if (m_unit == Unit::VU1 && vu1fast::enabled() && !m_state.dBitEnabled && !m_state.tBitEnabled)
    {
        m_cycle += vu1fast::run(m_state, vuCode, codeSize, vuData, dataSize, gs, memory, maxCycles);
        m_state.cycles = m_cycle;
        m_workingClip = m_state.clip;
        m_state.vf[0][0] = 0.0f;
        m_state.vf[0][1] = 0.0f;
        m_state.vf[0][2] = 0.0f;
        m_state.vf[0][3] = 1.0f;
        m_state.vi[0] = 0;
        if (vu1fast::t_ctx.stop)
        {
            static bool s_reported = false;
            if (!s_reported)
            {
                s_reported = true;
                RUNTIME_ERROR("[VU1 fast] stopped at pc=0x" << std::hex << m_state.pc << std::dec
                                                            << " (reserved instruction or PATH1 overflow)\n");
            }
        }
        if (useVuRounding && previousRoundingMode != -1)
            std::fesetround(previousRoundingMode);
        return;
    }
    const uint64_t budgetEnd = m_cycle + maxCycles;
    bool programEnded = false;
    while (m_cycle < budgetEnd && !m_stopRequested)
    {
        commitReadyPipelines();
        if (m_state.pc + 8u > codeSize)
            break;

        const DecodedInstructionPair decoded = getDecodedInstructionPairForPc(vuCode, codeSize, memory, m_state.pc);
        if (vu1fast::t_vu1Probe && vu1fast::t_vu1Probe->pcHits) // sho patch 0131: the VU1 check
            ++vu1fast::t_vu1Probe->pcHits[(m_state.pc & 0x3FFFu) >> 3];
        if (decoded.upperUsage.reserved || decoded.lowerUsage.reserved)
        {
            reportReservedInstruction(decoded.upperUsage.reserved, decoded.upperUsage.reserved ? decoded.upper : decoded.lower);
            break;
        }

        uint64_t readyCycle = calculatePairReadyCycle(decoded);
        while (readyCycle > m_cycle)
        {
            if (readyCycle >= budgetEnd)
            {
                advanceTo(budgetEnd);
                break;
            }
            advanceTo(readyCycle);
            readyCycle = calculatePairReadyCycle(decoded);
        }
        if (m_cycle >= budgetEnd)
            break;

        uint8_t writtenVi = 0u;
        int32_t oldVi = 0;
        for (uint32_t reg = 1; reg < 16u; ++reg)
        {
            if ((decoded.lowerUsage.viWrite & (1u << reg)) != 0u)
            {
                writtenVi = static_cast<uint8_t>(reg);
                oldVi = m_state.vi[reg];
                break;
            }
        }

        const VfAccess upperWrite = decoded.upperUsage.vfWrite;
        const VfAccess lowerWrite = decoded.lowerUsage.vfWrite;
        const bool hasUpperWrite = upperWrite.reg != 0u;
        const bool hasLowerWrite = lowerWrite.reg != 0u && decoded.suppressedLowerVf != lowerWrite.reg;
        const bool hasDistinctLowerWrite = hasLowerWrite && (!hasUpperWrite || lowerWrite.reg != upperWrite.reg);
        float oldUpperVf[4]{};
        float newUpperVf[4]{};
        float oldLowerVf[4]{};
        float newLowerVf[4]{};
        float oldAcc[4]{};
        float newAcc[4]{};
        if (hasUpperWrite)
            std::memcpy(oldUpperVf, m_state.vf[upperWrite.reg], sizeof(oldUpperVf));
        if (hasDistinctLowerWrite)
            std::memcpy(oldLowerVf, m_state.vf[lowerWrite.reg], sizeof(oldLowerVf));
        if (decoded.upperUsage.accWrite != 0u)
            std::memcpy(oldAcc, m_state.acc, sizeof(oldAcc));

        if (decoded.iBit)
        {
            execUpper(decoded.upper);
            float immediate = 0.0f;
            std::memcpy(&immediate, &decoded.lower, sizeof(immediate));
            m_state.i = normalizeOperand(immediate);
        }
        else if (decoded.upperVfShadowReg != 0u)
        {
            float oldVf[4]{};
            float upperVf[4]{};
            std::memcpy(oldVf,
                        m_state.vf[decoded.upperVfShadowReg],
                        sizeof(oldVf));
            execUpper(decoded.upper);
            std::memcpy(upperVf,
                        m_state.vf[decoded.upperVfShadowReg],
                        sizeof(upperVf));
            std::memcpy(m_state.vf[decoded.upperVfShadowReg],
                        oldVf,
                        sizeof(oldVf));
            execLower(decoded.lower, vuData, dataSize, gs, memory, decoded.upper);
            std::memcpy(m_state.vf[decoded.upperVfShadowReg],
                        upperVf,
                        sizeof(upperVf));
        }
        else
        {
            execUpper(decoded.upper);
            execLower(decoded.lower, vuData, dataSize, gs, memory, decoded.upper);
        }

        m_viBranchBackupValid = false;

        if (hasUpperWrite)
        {
            std::memcpy(newUpperVf, m_state.vf[upperWrite.reg], sizeof(newUpperVf));
            std::memcpy(m_state.vf[upperWrite.reg], oldUpperVf, sizeof(oldUpperVf));
            const uint32_t latency =
                decoded.upperUsage.vfLatency != 0u
                    ? decoded.upperUsage.vfLatency
                    : decoded.upperUsage.latency;
            queueVfWrite(upperWrite.reg, upperWrite.lanes, newUpperVf, latency);
        }
        if (hasDistinctLowerWrite)
        {
            std::memcpy(newLowerVf, m_state.vf[lowerWrite.reg], sizeof(newLowerVf));
            std::memcpy(m_state.vf[lowerWrite.reg], oldLowerVf, sizeof(oldLowerVf));
            const uint32_t latency = decoded.lowerUsage.vfLatency != 0u
                                         ? decoded.lowerUsage.vfLatency
                                         : decoded.lowerUsage.latency;
            queueVfWrite(lowerWrite.reg, lowerWrite.lanes, newLowerVf, latency);
        }
        if (decoded.upperUsage.accWrite != 0u)
        {
            std::memcpy(newAcc, m_state.acc, sizeof(newAcc));
            std::memcpy(m_state.acc, oldAcc, sizeof(oldAcc));
            // ACC is forwarded to the next upper instruction. Its arithmetic
            // flags still use the normal four-cycle FMAC timeline.
            queueAccWrite(decoded.upperUsage.accWrite, newAcc,
                          kAccForwardLatency);
        }
        if (writtenVi != 0u)
        {
            const int32_t newVi = m_state.vi[writtenVi];
            m_state.vi[writtenVi] = oldVi;
            const uint32_t latency =
                decoded.lowerUsage.viLatency != 0u
                    ? decoded.lowerUsage.viLatency
                    : decoded.lowerUsage.latency;
            queueViWrite(writtenVi, newVi, latency);
        }

        markPairWrites(decoded);
        if (writtenVi != 0u && decoded.lowerUsage.delaysNextBranchRead)
            recordViWriteForBranch(writtenVi, oldVi);

        m_state.vf[0][0] = 0.0f;
        m_state.vf[0][1] = 0.0f;
        m_state.vf[0][2] = 0.0f;
        m_state.vf[0][3] = 1.0f;
        m_state.vi[0] = 0;

        uint32_t nextPc = m_state.pc + 8u;
        if (nextPc >= codeSize)
            nextPc = 0u;
        m_state.pc = nextPc;

        if (m_state.branchPending)
        {
            if (m_state.branchDelay == 0u)
            {
                m_state.pc = m_state.branchTarget & microAddressMask();
                m_state.branchPending = false;
            }
            else
            {
                --m_state.branchDelay;
            }
        }

        const bool dHalt = decoded.dBit && m_state.dBitEnabled;
        const bool tHalt = decoded.tBit && m_state.tBitEnabled;
        const bool haltBit = dHalt || tHalt;
        const bool haltBranch = haltBit && decoded.lowerUsage.pipeline == PipelineBranch;

        if (m_state.haltAfterDelaySlot)
        {
            m_state.stoppedByD = m_pendingHaltD;
            m_state.stoppedByT = m_pendingHaltT;
            programEnded = true;
        }
        else if (m_state.ebit)
            programEnded = true;
        else if (haltBit && !haltBranch)
        {
            m_state.stoppedByD = dHalt;
            m_state.stoppedByT = tHalt;
            programEnded = true;
        }
        else if (decoded.eBit)
            m_state.ebit = true;
        else if (haltBranch)
        {
            m_state.haltAfterDelaySlot = true;
            m_pendingHaltD = dHalt;
            m_pendingHaltT = tHalt;
        }

        advanceOneCycle();
        if (programEnded)
            break;
    }

    if (programEnded)
    {
        flushPipelines();
        m_state.ebit = false;
        m_state.haltAfterDelaySlot = false;
        m_pendingHaltD = false;
        m_pendingHaltT = false;
    }
    m_state.cycles = m_cycle;
    if (useVuRounding && previousRoundingMode != -1)
        std::fesetround(previousRoundingMode);
}
