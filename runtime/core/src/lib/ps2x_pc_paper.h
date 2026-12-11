// port 2704: the PC SETTINGS page's paper -- old, torn, stained -- made once on the CPU as an RGBA picture (no GL in
// here; the caller makes it a texture). The page is 1240 x 730 layout units (the overlay's 1422 x 800 window, 16:9;
// port 2706: was 1100 in 1280 x 800).
#pragma once
#include <cstdint>
#include <vector>

namespace ps2xpaper
{
    enum Style
    {
        kTornNotebook = 0, // the top torn off where the binding was, two coffee rings
        kGrimyRipped = 1,  // torn all round, bitten corners, a fold crease, water stains and grime spots
        kTapedNote = 2,    // rough edges, a few stains (the overlay adds the masking tape)
        kOtherworld = 3,   // port 2705: kGrimyRipped gone dark and rusty, brown rules, blood, occult scribbles in ink
    };

    struct Paper
    {
        int w = 0, h = 0;          // texels
        float texelsPerUnit = 1.0f;
        std::vector<uint8_t> rgba; // w * h * 4, alpha 0 off the torn paper
        std::vector<int> rowL, rowR; // per texel row: the paper's first and last solid texel (-1 when none)
        std::vector<int> colT, colB; // per texel column: the same, top and bottom
    };

    // the page for `style`, texelsPerUnit texels per layout unit (1.5 is plenty: the paper is soft)
    void Make(int style, float texelsPerUnit, Paper &out);

    // port 2706: what fills the window behind the page (11-23: "it needs something to fill in the background").
    // All original, made from noise: a rusted wall of riveted plates, an old dark desk, a cracked damp plaster wall.
    enum Backdrop
    {
        kRustWall = 0,
        kOldDesk = 1,
        kDampPlaster = 2,
        kStainedRed = 3, // 11-23: like the game's Options menu's dark blood-red stained surface (made from noise)
    };
    // an opaque w x h RGBA picture of `style` (out.rowL etc. are left empty)
    void MakeBackdrop(int style, int w, int h, Paper &out);

    // port 2706 (11-23: "show the actual buttons"): the PC SETTINGS button pictures, drawn here in the project's
    // own icon style (project file button-icons/: a dark disc with a light rim, the symbol in its colour), one row
    // of cells cs x cs: 0 cross, 1 circle, 2 square, 3 triangle (PlayStation), 4 a plain disc (an Xbox face: the
    // letter is written over it), 5 a d-pad with left / right lit, 6-7 a shoulder button (a pill two cells wide; its
    // name is written over it)
    enum ButtonCell
    {
        kBtnCross = 0,
        kBtnCircle = 1,
        kBtnSquare = 2,
        kBtnTriangle = 3,
        kBtnDisc = 4,
        kBtnDpadLR = 5,
        kBtnPill = 6, // two cells wide
        kInkCross = 8, // 8-11: the PlayStation symbols alone, white strokes (tinted when drawn: written like the text)
        kInkCircle = 9,
        kInkSquare = 10,
        kInkTriangle = 11,
        kBtnCells = 12,
    };
    void MakeButtonIcons(int cs, Paper &out);
} // namespace ps2xpaper
