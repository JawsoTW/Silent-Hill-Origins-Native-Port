// test driver: compare native option builds with the Python option paks
#include "pak.h"
#include "sound.h"
#include "geo.h"
#include "v2.h"
#include "light.h"
#include "movies.h"
#include <cstdlib>
#include <atomic>
#include <thread>
#include <cstdio>
#include <cstring>
using namespace pt;

static int compare(const std::map<Bytes, Bytes> &got, const std::map<Bytes, Bytes> &want)
{
    int same = 0, bad = 0;
    for (auto &kv : want)
    {
        auto it = got.find(kv.first);
        if (it == got.end())
        {
            printf("  missing %s\n", kv.first.c_str());
            bad++;
        }
        else if (it->second != kv.second)
        {
            size_t i = 0;
            while (i < it->second.size() && i < kv.second.size() && it->second[i] == kv.second[i])
                i++;
            printf("  differs %s (got %zu, want %zu, first diff at %zu)\n", kv.first.c_str(), it->second.size(), kv.second.size(), i);
            bad++;
        }
        else
            same++;
    }
    for (auto &kv : got)
        if (!want.count(kv.first))
        {
            printf("  extra %s\n", kv.first.c_str());
            bad++;
        }
    printf("%d same, %d differ\n", same, bad);
    return bad ? 1 : 0;
}

int main(int argc, char **argv)
{
    try
    {
        if (argc >= 4 && !strcmp(argv[1], "sound"))
        {
            // sound <ps2> <psp|-> <ref pak>
            Game ps2(argv[2]);
            std::unique_ptr<Game> psp;
            if (strcmp(argv[3], "-"))
                psp.reset(new Game(argv[3]));
            auto got = sound_build(ps2, psp.get(), [](const std::string &s) { say(s); });
            auto want = pak_changed(ps2, argv[4]);
            return compare(got, want);
        }
        if (argc >= 5 && !strncmp(argv[1], "v2", 2))
        {
            // v2 <ps2> <folder of option paks> <out> [comp] [threads]
            // v2part <ps2> <folder> <part file> <from> <to> [threads]; v2final <ps2> <folder> <out> <comp> <threads> <parts...>
            Game ps2(argv[2]);
            std::map<std::vector<Opt>, std::shared_ptr<View>> views;
            std::string w = argv[3];
            for (auto &o : ORDER)
            {
                std::string p = w + "/" + opt_name(o) + ".pak";
                if (is_file(p))
                    views[{o}] = pak_view(ps2, p);
            }
            for (auto &pr : PAIRS)
            {
                std::string p = w + "/" + opt_name(pr.first) + "+" + opt_name(pr.second) + ".pak";
                if (is_file(p))
                    views[{pr.first, pr.second}] = pak_view(ps2, p);
            }
            V2Builder b(ps2, views, [](const std::string &s) { say(s); });
            if (!strcmp(argv[1], "v2part"))
            {
                size_t from = atoi(argv[5]), to = std::min<size_t>(atoi(argv[6]), b.members.size());
                int th = argc > 7 ? atoi(argv[7]) : 2;
                std::vector<Bytes> res(to > from ? to - from : 0);
                std::atomic<size_t> next{from};
                auto work = [&] {
                    for (size_t i; (i = next++) < to;)
                        res[i - from] = b.member(i).save();
                };
                std::vector<std::thread> ts;
                for (int i = 0; i < th; i++)
                    ts.emplace_back(work);
                for (auto &t : ts)
                    t.join();
                Bytes all;
                for (auto &r : res)
                    all += r;
                write_file(argv[4], all);
                printf("%zu files of %zu, members %zu-%zu\n", res.size(), b.members.size(), from, to);
                return 0;
            }
            if (!strcmp(argv[1], "v2final"))
            {
                Assembler as(b, argv[4], atoi(argv[5]), 19, atoi(argv[6]));
                size_t n = 0;
                for (int i = 7; i < argc; i++)
                {
                    Bytes d = read_file(argv[i]);
                    size_t p = 0;
                    while (p < d.size())
                    {
                        MemberOut mo = MemberOut::load(d, p);
                        as.add(n++, mo);
                    }
                }
                printf("%zu files read\n", n);
                as.finish();
                return 0;
            }
            b.build(argv[4], argc > 5 ? atoi(argv[5]) : 2, 19, argc > 6 ? atoi(argv[6]) : 2);
            return 0;
        }
        if (argc >= 5 && !strcmp(argv[1], "light"))
        {
            Game a(argv[2]), b(argv[3]);
            write_file(argv[4], light_build(a, b, [](const std::string &s) { say(s); }));
            return 0;
        }
        if (argc >= 4 && !strcmp(argv[1], "roomlight"))
        {
            Game b(argv[2]);
            write_file(argv[3], room_light_build(b, nullptr, [](const std::string &s) { say(s); }));
            return 0;
        }
        if (argc >= 5 && !strcmp(argv[1], "clip"))
        {
            write_file(argv[4], psp_clip(argv[2], argv[3]));
            return 0;
        }
        if (argc >= 5 && !strcmp(argv[1], "pss"))
        {
            // pss <clip .mpg> <0|1 wide> <out.PSS>
            Bytes es = encode_es(read_file(argv[2]), atoi(argv[3]) != 0);
            write_file(std::string(argv[4]) + ".m2v", es);
            write_file(argv[4], mux_pss(es));
            printf("%zu pictures\n", es_pictures(es));
            return 0;
        }
        if (argc >= 6 && !strcmp(argv[1], "geo"))
        {
            // geo <content> <ps2> <psp> <ref pak>
            Game ps2(argv[3]), psp(argv[4]);
            GameMembers a(ps2), b(psp);
            gm::TEMPLATES.clear();
            auto got = port_game(a, b, [](const std::string &s) { say(s); }, (uint32_t)atoi(argv[2]));
            auto want = pak_changed(ps2, argv[5]);
            return compare(got, want);
        }
    }
    catch (PyError &e)
    {
        printf("error: %s\n", e.what());
        return 1;
    }
    return 2;
}
