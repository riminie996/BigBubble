# SMG2_BigBubble
BigBubble will be available in SMG2!

Most of the code was taken from the SMG1 Decompilation Repository.
I'm really grateful for their work.
https://github.com/smgcommunity/petari

### The following new objects will be added:
- BigBubbleGenerator
- BigBubbleMoveLimitter
- BigBubbleSwitchArea
- BigBubbleCameraArea 

## How to
You need to place BigBubble.arc in ObjectData, and please import the contents of ParticleData into Effect.arc.

When placing objects within a level, be sure to name them "BigBubbleGenerator" or "BigObstructBubbleGenerator" instead of "BigBubble," and configure their Obj_Arg settings.

The Obj_Arg settings differ slightly from those in the original SMG1 and are as follows:
- Obj_Arg0: Interval at which bubbles spawn
- Obj_Arg1: Minimum bubble size
- Obj_Arg2: Maximum bubble size
- Obj_Arg3: ID to link with BigBubbleMoveLimitter
- Obj_Arg5: Shape
- Obj_Arg7: Whether bubbles shrink over time

## Additionally

If you add “PointerGuidance_BigBubble” to the
“Layout_PointerGuidance” entry in MessageData/[Language]/LayoutMessage.arc, the message will be displayed.

In the Japanese version of SMG1, the message reads,
“[icon:AButton]で オオアワに空気を吹きかけてください”
but in SMG2, the font for the character “吹” is missing, so you’ll need to change it to hiragana or add a texture.