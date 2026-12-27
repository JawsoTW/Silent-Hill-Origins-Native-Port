/* port 14506 (12-25: "make the sliders used the normal sliders the game uses in the options menu, but just make
   it 0-100 easier much better sliding without actually saying the number, also they don't work because the new ones
   overlap anyway", "Rename play sound in background to sound in background in options"). Plain C.
     - MUSIC, EFFECTS and CUTSCENE VOLUME on the Options screen are the game's own SLIDERBUTTONs again (its track and
       knob pictures, its highlight), one 1% step a press instead of the game's 10% (held: 14401's repeat, the steps
       growing to 2% and 3% the longer it is held), no number drawn; the PC port draws nothing over them any more.
       Their levels are still 12501's (the knob is set from them every frame).
     - PLAY SOUND IN BACKGROUND is called SOUND IN BACKGROUND; one press turns it over once (the same press seen
       twice within 150 ms is not taken again).
   This file: the switch, the knob's run and the step for a held press. PS2X_14506_OFF=1: 14502's sliders. */
#ifndef PS2X_OPTIONS_14506_H
#define PS2X_OPTIONS_14506_H
#ifdef __cplusplus
extern "C" {
#endif

int ps2xOpt14506On(void);          /* 1 unless PS2X_14506_OFF=1 or 14502 is off (logs once) */
float ps2xOpt14506KnobX0(void);    /* the knob picture's x at 0% and 100% (the game's minxslider / maxxslider) */
float ps2xOpt14506KnobX1(void);
float ps2xOpt14506KnobY(float rowY); /* the knob picture's ypos for a row (16 x 16, 8 under the row's ypos) */
float ps2xOpt14506Knob(int pct);   /* the knob's x for a level, 0 .. 100 */
int ps2xOpt14506Step(long long heldNs); /* the step for a press held this long (1, then 2 after 1 s, 3 after 2 s) */

#ifdef __cplusplus
}
#endif
#endif
