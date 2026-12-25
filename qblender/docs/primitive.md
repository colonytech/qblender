# primitive

the qblender mark is a scene that turns its worlds and comes back square. this page draws it from text.

## law

each world is the one before it turned 30° and scaled by √3 − 1, about 0.73205. its corners sit (√3 − 1)/2 of the way along each side of the world before, about 0.36603, taken clockwise from each corner. three turns bring the world back to the scene's orientation, one level deeper.

## mark

- **canvas.** 512 by 512, transparent, centre at 256, 256.
- **scene.** a square frame: the outer square runs from 64 to 448 on both axes, the inner square from 96 to 416. the frame is 32 wide.
- **first world, turned 30°.** corners at:
  - 213.13, 96
  - 416, 213.13
  - 298.87, 416
  - 96, 298.87

  side 234.26. its corners touch the frame's inner edge.
- **second world, turned 60°.** corners at:
  - 287.387, 138.873
  - 373.127, 287.387
  - 224.613, 373.127
  - 138.873, 224.613

  side 171.49. its corners touch the first world's sides.
- **third world, turned 90°.** an upright square from 193.23 to 318.77 on both axes, side 125.54. its corners touch the second world's sides.
- **fill.** all five squares form one shape filled even-odd:
  - frame: solid
  - between the frame and the first world: open
  - first world: solid
  - second world: open
  - third world: solid
- **colour.** black for the light mark, white for the dark mark.

## favicon

the same law in two turns of 45°, for 16 and 32.

- **canvas.** 16 by 16.
- **square.** from 2 to 14, solid.
- **diamond.** corners at the square's side midpoints: 8, 2 · 14, 8 · 8, 14 · 2, 8. open.
- **centre square.** from 5 to 11, solid.
- **fill.** even-odd, black.

## plate

- **canvas.** 1280 by 640 on white.
- **frame.** a hairline at 28.5, 28.5, 1223 by 583, black at 12 %.
- **corner marks.** 28-unit crosses on the four frame corners, black at 38 %, 1 wide.
- **guides.** dotted lines through 640, 320, black at 16 %, 1.5 wide, dashes 2 on and 6 off:
  - vertical from 85 to 555
  - horizontal from 400 to 880
- **mark.** scaled 0.8 about the canvas centre, 307.2 tall, from 166.4 to 473.6.
