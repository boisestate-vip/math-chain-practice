## Step B (Colby) | x = y + z

Package: `step_b_colbydallen` (lowercase to follow ROS 2 naming guidelines).

    - If you want it to match the Step A style exactly, 
      I can rename it to `stepB_ColbyDAllen`.

## Optional Visual Vectors

    -- Ignore package `step_b_viz`. It publishes a 
       `MarkerArray` on `/vector_markers` and
        launches RViz with a preloaded config. 




## NOTES | COMMANDS

~~~~ STEP A ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~`

~~~ NEW TERMINAL ~~~

cd ~/math_chain_practice_ws
source install/setup.bash
colcon build --symlink-install

ros2 run stepA_qeftser step_a

~~~ NEW TERMINAL ~~~

ros2 topic echo /stepA --once

~~~~ STEP B ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~`

~~~ NEW TERMINAL ~~~

cd ~/math_chain_practice_ws
source install/setup.bash
colcon build --symlink-install

ros2 run step_b_colbydallen step_b

~~~ NEW TERMINAL ~~~

ros2 topic echo /stepB --once

~~~ ALT. TERMINAL (Launch both stepA and stepB nodes) ~~~

ros2 launch step_b_colbydallen step_b.launch.py

ros2 topic echo /stepA --once
ros2 topic echo /stepB --once

~~~ ALT. TERMINAL (This is **optional** and not required to implement Steps C–N.) ~~~

ros2 launch step_b_viz viz_b.launch.py

~~~~ ...... ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~`



