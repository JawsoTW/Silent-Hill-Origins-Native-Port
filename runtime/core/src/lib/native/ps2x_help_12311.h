/* port 12311: one short help line for the choice now showing, for the graphics lines of ports 11700-12309
 * (12-24: "Make the descriptions fit as well on screen and in the launcher, if it's better seperate it per
 * highlighted setting ... Do this for everything that needs it").
 * Plain C, header only, so the game and the launcher share one table without a new build line.
 * key = the launcher's ini key, shown = the choice's name as the line shows it ("OFF", "GTAO HALF", "16X", "110%").
 * Returns NULL when there's no short line (the old whole-line help is used then). PS2X_12311_OFF=1: always NULL.
 * Each line is kept to about 90 letters, so it fits on one line in PC Settings at full size and in the launcher. */
#ifndef PS2X_HELP_12311_H
#define PS2X_HELP_12311_H

#include <stdlib.h>
#include <string.h>

typedef struct Ps2xHelp12311
{
    const char *key, *shown, *line; /* shown NULL: any other choice of that key */
} Ps2xHelp12311;

static const Ps2xHelp12311 kPs2xHelp12311[] = {
    {"ambient_occlusion", "OFF", "OFF: no extra shading where surfaces meet."},
    {"ambient_occlusion", "GTAO HALF", "GTAO HALF: soft shade in corners, under furniture and round feet. Light on the GPU."},
    {"ambient_occlusion", "GTAO FULL", "GTAO FULL: the same shade worked out at full size, finer and stronger. Costs more."},
    {"reflections", "OFF", "OFF: floors and glass look as the game draws them."},
    {"reflections", "LOW", "LOW: soft wet-look reflections on shiny floors and glass. Light on the GPU."},
    {"reflections", "HIGH", "HIGH: sharper reflections on shiny floors and glass, reaching further. Costs more."},
    {"color_grading", "OFF", "OFF: the game's own colours."},
    {"color_grading", "PS2 TV", "PS2 TV: the colours as on an old CRT television. Menus keep their colours."},
    {"color_grading", "FILM", "FILM: soft film contrast. Menus keep their colours."},
    {"color_grading", "COLD", "COLD: less colour, with a cold cast. Menus keep their colours."},
    {"color_grading", "WARM", "WARM: an old-photo warmth. Menus keep their colours."},
    {"texture_filtering", "OFF", "OFF: the game's own filtering. Floors seen at a shallow angle blur with distance."},
    {"texture_filtering", "2X", "2X: floors and walls seen at an angle stay a little sharper further away."},
    {"texture_filtering", "4X", "4X: floors and walls seen at an angle stay sharper further away. Nearly free."},
    {"texture_filtering", "8X", "8X: sharper still at a distance. Nearly free on most GPUs."},
    {"texture_filtering", "16X", "16X: the sharpest at a distance. Nearly free on most GPUs."},
    {"sharpening", "OFF", "OFF: the picture as it is drawn."},
    {"sharpening", NULL, "Brings out stone, wood, cloth and faces in the middle tones. Higher is stronger."},
    {"surface_detail", "OFF", "OFF: the PS2's smooth flashlight light on walls and floors."},
    {"surface_detail", "LOW", "LOW: cracks, bricks and boards catch the flashlight with small bumps."},
    {"surface_detail", "HIGH", "HIGH: deeper bumps that stand out more under the flashlight."},
    {"model_rounding", "OFF", "OFF: the characters' PS2 shapes."},
    {"model_rounding", "LOW", "LOW: smoother heads, shoulders and arms. From the next room."},
    {"model_rounding", "HIGH", "HIGH: smoother still, costs a little more. From the next room."},
    {"volumetric_fog", "OFF", "OFF: the game's fog. The flashlight beam doesn't light it."},
    {"volumetric_fog", "LOW", "LOW: the flashlight beam lights up the fog it passes through."},
    {"volumetric_fog", "HIGH", "HIGH: the lit beam in the fog, smoother. Costs more."},
    {"fog_style", "ORIGINAL", "ORIGINAL: the game's even outdoor fog."},
    {"fog_style", "SOFT DRIFTING", "SOFT DRIFTING: outdoor fog drifts in thicker and thinner patches on a slow wind."},
    {"fog_amount", "ORIGINAL", "ORIGINAL: all of the game's drifting fog sheets outdoors."},
    {"fog_amount", "MEDIUM", "MEDIUM: 2/3 of the fog sheets, each thicker, so it looks about as deep. Faster."},
    {"fog_amount", "LOW", "LOW: 1/3 of the fog sheets, each thicker. The fastest, for weaker PCs."},
    {"distance_fog", "ORIGINAL", "ORIGINAL: the game's distance fog."},
    {"distance_fog", "HIGH", "HIGH: worked out for every pixel, no bands, a little thicker low down."},
    {"distance_fog", "SMOOTH", "SMOOTH: a light haze close up that thickens steadily with distance."},
    {"distance_fog", "DEEP", "DEEP: clear close up, then the fog thickens quickly."},
    {"falling_ash", "OFF", "OFF: no falling ash."},
    {"falling_ash", "LOW", "LOW: grey ash drifts down in the fog town's streets. Outdoors only."},
    {"falling_ash", "HIGH", "HIGH: more ash flakes. Costs more."},
    {"blood_rain", "OFF", "OFF: no rain."},
    {"blood_rain", "LOW", "LOW: dark red rain in the Otherworld town's streets. Outdoors only."},
    {"blood_rain", "HIGH", "HIGH: more rain drops. Costs more."},
    {"hdr_output", "OFF", "OFF: a normal picture. HDR needs VULKAN and HDR turned on in Windows."},
    {"hdr_output", "ON", "ON: HDR with the game's own colours. Needs VULKAN and HDR turned on in Windows."},
    {"hdr_output", "VIVID", "VIVID: HDR with brighter lamps and flashlight. Needs VULKAN and Windows HDR."},
    {"cutscene_dof", "OFF", "OFF: cutscenes stay sharp."},
    {"cutscene_dof", "LOW", "LOW: in cutscenes, what's out of the camera's focus goes soft. Never in play."},
    {"cutscene_dof", "HIGH", "HIGH: stronger cutscene blur. Costs more. Never in play."},
    {"field_of_view", "GAME", "GAME: the game's own view."},
    {"field_of_view", NULL, "Shows more around Travis in play. Cutscenes and menus keep the game's framing."},
    {"ground_fog", "OFF", "OFF: no ground fog."},
    {"ground_fog", "LOW", "LOW: a thin layer of fog lying on the ground outdoors."},
    {"ground_fog", "HIGH", "HIGH: deep, thick fog lying on the ground outdoors."},
    {"fog_lights", "OFF", "OFF: lights stay as the game draws them."},
    {"fog_lights", "ON", "ON: lamps, lit windows and screens glow softly into the fog around them."},
    /* port 12312: WEATHER (FALLING ASH + BLOOD RAIN as one line) and PS2 SOFTENING */
    {"weather", "OFF", "OFF: no falling ash or blood rain."},
    {"weather", "ON", "ON: ash falls in the fog town and blood rain in the Otherworld town, outdoors."},
    {"ps2_softening", "OFF", "OFF: fire, ash and other effects drawn sharp."},
    {"ps2_softening", "ON", "ON: fire, ash and other effects slightly soft, as on a PS2."},
    /* port 13402: RAIN STYLE */
    {"rain_style", "PSP", "PSP: the game's own unused rain: thin grey streaks and grey splashes."},
    {"rain_style", "ENHANCED", "ENHANCED: our fine dark red rain that stops at the ground."},
    /* port 13409: RAIN COLOUR */
    {"rain_colour", "BLOOD", "BLOOD: the Otherworld town's rain is dark red."},
    {"rain_colour", "NORMAL", "NORMAL: ordinary grey rain, like water."},
    {"rain_colour", "KILLS", "KILLS: grey rain that turns to blood the more monsters you kill (all red at 100)."},
    {"rain_colour", "BUTCHER", "BUTCHER: normal rain; blood rain once you've beaten the game before and killed 100+ monsters."}, /* port 13410 */
};

static inline int ps2xHelp12311Off(void)
{
    static int off = -1;
    if (off < 0)
    {
        const char *e = getenv("PS2X_12311_OFF");
        off = e && *e == '1';
    }
    return off;
}

/* the short line for this choice, or NULL */
static inline const char *ps2xHelp12311(const char *key, const char *shown)
{
    size_t i;
    const char *any = NULL;
    if (!key || !shown || ps2xHelp12311Off())
        return NULL;
    for (i = 0; i < sizeof kPs2xHelp12311 / sizeof kPs2xHelp12311[0]; ++i)
        if (strcmp(kPs2xHelp12311[i].key, key) == 0)
        {
            if (!kPs2xHelp12311[i].shown)
                any = kPs2xHelp12311[i].line;
            else if (strcmp(kPs2xHelp12311[i].shown, shown) == 0)
                return kPs2xHelp12311[i].line;
        }
    return any;
}

#endif
