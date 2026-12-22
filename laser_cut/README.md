# Laser-Cut Enclosure Files

These are our laser-cutting project files (.xs for xTool Creative Space) used to prototype the Calvin Cube's outer electronics box. So far, all physical iterations have been cut from .16 inch cardboard before eventually move to plywood for the final version.

## Box Iterations

* **Iteration 1 (individual panels):**
Our original layout was comprised of multiple laser-cut parts we designed based on the undergraduate prototype & split into separate face files:
  * [Calvin_Electronics_Box_v1_BOTTOM.xs](Calvin_Electronics_Box_v1_BOTTOM.xs) | the bottom base panel
  * [Calvin_Electronics_Box_v1_FRONT(matrix).xs](Calvin_Electronics_Box_v1_FRONT(matrix).xs) | the front panel; cut out to mount the 64x32 HUB75 LED matrix.
  * [Calvin_Electronics_Box_v1_OP.xs](Calvin_Electronics_Box_v1_OP.xs) | the top panel layout

* **Iteration 2 (coordinated tabbed enclosure):**
  * [box_file_v2.xs](box_file_v2.xs) | Realizing the pitfalls of this structure (notably, the overreliance on our notoriously flimsy tape), we transitioned to use a full-box layout generated using the (goated) **[TabbedBoxMaker](https://github.com/paulh-rnd/TabbedBoxMaker#)** CLI tool so  that our walls automatically interlocked more cleanly.
  * Our  specific dimensions were: 275.7 x 147.7 x 100 mm, 4 mm material thickness, 10 mm tabs, 0.1 mm kerf. That means to produce this, one can open Windows PowerShell & paste the exact command: **python boxmaker.py --length 275.7 --width 147.7 --height 100 --tab 10 --thickness 4 --kerf 0.1 --inside --output third_box.svg**.

## Future Plans!
* We want to expand the box dimensions slightly to accommodate a screen protector, which will most likely be a 3D-printed bezel with heat-set inserts holding a clear acrylic cover over the LED matrix. The aim of this component is to promote classroom durability.
* We would also like to transition from our 0.16 in cardboard prototypes to laser-cut plywood once we are done adjusting the hardware structure based on user testing. This may be a task for the next group of undergrad students who pick up this project.
