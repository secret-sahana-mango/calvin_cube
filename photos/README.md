
# Build Progression Photos

Here is some visual documentation of our journey through the Calvin Cube's wiring, assembly, matrix debugging, and enclosure prototyping at UT Austin's Hello Maker Lab.

#### 1. We commenced with our early wiring, testing the HUB75 ribbon cable pinout on a breadboard.
![Ribbon Wiring](01_ribbon_wiring.png)

#### 2. After we received some more erratic & flaky signals from the HUB75, we spent quite awhile debugging what had happened and modifying our initial pinout strategy.
![Matrix Debugging](02_matrix_debugging1.png)
![Matrix Debugging](02_matrix_debugging2.png)

#### 3. We finally confirmed the correct pin mapping & clock configuration, and our matrix ended up showing the correct clean color output. We immediately started testing our ability to program this by implementing playable square graphics.

The matrix is working!

![Matrix Working](03_matrix_working.png)


Woah, a test square appeared.

![Game Square Test](04_game_square_test1.png)


Let's make it move around!

https://github.com/user-attachments/assets/6d0b77b4-d083-4484-931e-37dbe30c499b


#### 4. This is an assembly of the interlocking tabbed cardboard box (from TabbedBoxMaker) which we created to house all of our internal ESP32, wiring, and other display components.

![Enclosure Interior](05_enclosure_interior.png)
![All Components Inside](06_all_components_inside.png)
