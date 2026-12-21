# Laser-Cut Enclosure Files

Laser-cutting project files (`.xs` for xTool Creative Space) used to prototype the Calvin Cube's outer electronics box. So far, all physical iterations have been cut from `0.16 in` cardboard before moving to plywood for the final version.

## Box Iterations

* **Iteration 1 (`v1` individual panels):** Early multi-piece layout inherited/adapted from the undergraduate prototype, split into separate face files:
  * [`Calvin_Electronics_Box_v1_BOTTOM.xs`](Calvin_Electronics_Box_v1_BOTTOM.xs) | Bottom base panel
  * [`Calvin_Electronics_Box_v1_FRONT(matrix).xs`](Calvin_Electronics_Box_v1_FRONT(matrix).xs) | Front panel cut out to mount the 64x32 HUB75 LED matrix
  * [`Calvin_Electronics_Box_v1_OP.xs`](Calvin_Electronics_Box_v1_OP.xs) | Operator/top panel layout

* **Iteration 2 (`v2` tabbed enclosure):**
  * [`box_file_v2.xs`](box_file_v2.xs) | Updated full-box layout generated using [`TabbedBoxMaker`](https://github.com) (`275.7 x 147.7 x 100 mm`, `4 mm` material thickness, `10 mm` tabs, `0.1 mm` kerf) so the walls interlock cleanly without relying purely on tape.

## Future Enclosure Plans
* **Screen Protection:** Expand the box dimensions slightly to accommodate a 3D-printed bezel with heat-set inserts holding a clear acrylic cover over the LED matrix for classroom durability.
* **Final Material:** Transition from `0.16 in` cardboard prototypes to laser-cut plywood once wiring and tactile mode-switching hardware are finalized.
