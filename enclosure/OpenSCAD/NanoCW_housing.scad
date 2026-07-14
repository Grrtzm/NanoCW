$fn = 96;

use <simple_fillets_v2.scad>

// ============================================================
// LCD 1602 dimensions
// ============================================================

// PCB
pcb_width       = 80;
pcb_height      = 36;
pcb_thickness   = 1.6;

// Display housing
display_width   = 71.2;
display_height  = 24;
display_depth   = 7.2;

// Visible window
window_width    = 64.6;
window_height   = 15;
window_depth    = 1;

// Distance between mounting holes
hole_spacing_x  = 75.15;
hole_spacing_y  = 31.075;

// Holes in the PCB
pcb_hole_diameter = 3;

// Mounting bosses
mount_height        = 7.25;
mount_diameter      = 7.5;
mount_hole_diameter = 2.4;

// Fillets
mount_fillet_radius = 1.5;

// Clearance between display and mounting structure
display_clearance = 0.25;

// Arduino Nano 3.0 dimensions
nanowidth = 18.2;
nanolength = 43.2;

// ============================================================
// Positions of the four mounting holes
// ============================================================

module lcd1602_mount_positions()
{
    for (x = [-hole_spacing_x / 2, hole_spacing_x / 2])
    {
        for (y = [-hole_spacing_y / 2, hole_spacing_y / 2])
        {
            translate([x, y, 0])
                children();
        }
    }
}


// ============================================================
// Model of the complete LCD
// ============================================================

module lcd1602()
{
    // Display housing
    difference()
    {
        translate([0, 0, -display_depth / 2])
            cube(
                [
                    display_width,
                    display_height,
                    display_depth
                ],
                center = true
            );

        // Visible window on the top side
        translate([0, 0, -0.49])
            cube(
                [
                    window_width,
                    window_height,
                    window_depth
                ],
                center = true
            );
    }

    // PCB
    translate([
        0,
        0,
        -display_depth - pcb_thickness / 2
    ])
    {
        difference()
        {
            cube(
                [
                    pcb_width,
                    pcb_height,
                    pcb_thickness
                ],
                center = true
            );

            lcd1602_mount_positions()
                cylinder(
                    h = pcb_thickness + 2,
                    d = pcb_hole_diameter,
                    center = true
                );
        }
    }
}

// ============================================================
// Volume subtracted from the mounting structure
// ============================================================

module lcd1602_display_clearance(clearance = display_clearance)
{
    // Only the display housing is subtracted.
    // The PCB is not subtracted, because the mounting bosses
    // must pass through the mounting holes in the PCB.

    translate([0, 0, -display_depth / 2])
        cube(
            [
                display_width  + 2 * clearance,
                display_height + 2 * clearance,
                display_depth  + 2 * clearance
            ],
            center = true
        );
}

// ============================================================
// One mounting boss
// ============================================================

module lcd1602_mount_boss()
{
    difference(){
        union(){
            // Cylindrical mounting boss:
            // Runs from z = -mount_height to z = 0
            translate([0, 0, -mount_height / 2])
                cylinder(
                    h = mount_height,
                    d = mount_diameter,
                    center = true
                );

            // Fillet at z = 0, mirrored downward
            mirror([0, 0, 1])
                cylinder_fillet_outside(
                    mount_diameter / 2,
                    mount_fillet_radius
                );
        }

        // Screw hole through the complete mounting boss
        translate([0, 0, -mount_height / 2])
            cylinder(
                h = mount_height + 0.2,
                d = mount_hole_diameter,
                center = true
            );
    }
}


// ============================================================
// Four mounting bosses with display cut-out
// ============================================================

module lcd1602holes(clearance = display_clearance)
{
    difference(){
        union(){
            lcd1602_mount_positions()
                lcd1602_mount_boss();
        }

        // Subtracts space for the display from the fillets
        lcd1602_display_clearance(clearance);
    }
}


// ============================================================
// Example view
// ============================================================

module displayhole(){
    translate([0,0,2]) cube([window_width,window_height,4.1],center=true);
}

module buzzer(){
    color("darkgrey"){
        translate([0,0,-8.2/2]) cylinder(h=8.2,d=12,center=true);
        cylinder(h=8.2,d=2.6,center=true);
    }
}

module buzzermount(fillet_radius = 1.5){
    difference(){
        union(){
            // Boss
            translate([0,0,-8.2/2])
                difference()
                {
                    cylinder(h=8.19,d=16,center=true);
                    union(){
                        cylinder(h=8.2,d=12.2,center=true);
                        translate([6.9,0,0]) cylinder(h=8.2,d=1.6,center=true); // Mounting screw
                    }
                }

            // Fillet at the top side (z = 0), extending downward
            mirror([0,0,1])
                difference(){
                    cylinder_fillet_outside(8, fillet_radius);

                    // Reopen the inner section
                    cylinder(
                        h = fillet_radius + 0.05,
                        d = 12.2,
                        center = false
                    );
                }
        }
    }
}

module encoderswitch(){
    translate([0,0,5]) cylinder(h=5,d=4.89,center=true);
    translate([0,0,10]) cylinder(h=5,d=6,center=true);
    translate([0,0,0.5]) cylinder(h=5,d=7,center=true);
    translate([0,0,-2.85/2]) cube([12.2,12,2.85],center=true);
}

module encodermount(fillet_radius = 1.5){
    encoder_width  = 12.6;
    encoder_height = 12.2;

    wall_width  = 3;
    mount_height = 4.5;

    outer_width  = encoder_width  + 2 * wall_width;
    outer_height = encoder_height + 2 * wall_width;

    screw_offset_x = encoder_width  / 2 + 1.2;
    screw_offset_y = encoder_height / 2 + 1.2;
    screw_diameter = 1.8;

    difference(){
        union(){
            // Rectangular mounting boss:
            // Runs from z = -mount_height to z = 0
            translate([0, 0, -mount_height / 2])
                cube(
                    [outer_width, outer_height, mount_height],
                    center = true
                );

            // Fillet only along the outer edge at z = 0,
            // extending downward along the mounting boss
            translate([
                -outer_width / 2,
                -outer_height / 2,
                0
            ])
                mirror([0, 0, 1])
                    cube_fillet_outside(
                        outer_width,
                        outer_height,
                        fillet_radius
                    );
        }

        // Central cut-out
        translate([0, 0, -mount_height / 2])
            cube(
                [
                    encoder_width,
                    encoder_height,
                    mount_height + 0.02
                ],
                center = true
            );

        // Four mounting holes
        for (x = [-screw_offset_x, screw_offset_x])
        {
            for (y = [-screw_offset_y, screw_offset_y])
            {
                translate([x, y, -mount_height / 2])
                    cylinder(
                        h = mount_height + 2 * fillet_radius + 0.2,
                        d = screw_diameter,
                        center = true
                    );
            }
        }
    }
}

module nano(){
 // Pcb 1.7mm
 // 43.2 x 18
 // Pins protrude 8.5 mm on both sides
 // The USB connector is 3 x 8 mm and is located on the front-enclosure side; a cut-out of 11.5 x 7.5 mm may be suitable.
  color("blue") translate([0,0,-0.501]){
    translate([0,0,-(8.5+(1.7/2))]) cube([nanolength,18,1.7],center=true); // Pcb
    translate([0,((nanowidth/2)-(2.5/2)),-(8.5+(1.7/2))-(8.5/2)]) cube([38,2.5,8.5],center=true); // Row of pins
    translate([0,-((nanowidth/2)-(2.5/2)),-(8.5+(1.7/2))-(8.5/2)]) cube([38,2.5,8.5],center=true); // Row of pins
    translate([-((nanolength/2)-(5/2)),0,-8.5+(8.5/2)]) cube([5,7.3,8.5],center=true); // USBasp pins
    translate([((nanolength/2)-(5/2)),0,-8.5+(3/2)]) cube([12.1,5,3],center=true); // USB connector
    color("green") translate([((nanolength/2)-(5/2)),0,-8.5+(3/2)]) cube([17,12,8],center=true); // USB connector (with clearance)
  }
}

module nanomount(fillet_radius = 1.5)
{
    mount_height     = 9;
    frame_extra_z    = 1.7;
    frame_height     = mount_height + frame_extra_z;

    frame_wall       = 3;

    support_size     = 2.5;
    hole_diameter    = 1.8;
    hole_offset      = 1;

    outer_length     = nanolength + 2 * frame_wall;
    outer_width      = nanowidth  + 2 * frame_wall;

    support_offset_x = nanolength / 2 - support_size / 2;
    support_offset_y = nanowidth  / 2 - support_size / 2;

    hole_offset_x    = nanolength / 2 + hole_offset;
    hole_offset_y    = nanowidth  / 2 + hole_offset;


    // --------------------------------------------------------
    // One square support post with outer fillet
    // --------------------------------------------------------

    module support()
    {
        union()
        {
            translate([0, 0, -mount_height / 2])
                cube(
                    [support_size, support_size, mount_height],
                    center = true
                );

            // Cube_fillet_outside() starts at the bottom-left corner
            translate([
                -support_size / 2,
                -support_size / 2,
                0
            ])
                mirror([0, 0, 1])
                    cube_fillet_outside(
                        support_size,
                        support_size,
                        fillet_radius
                    );
        }
    }


    // --------------------------------------------------------
    // Four support posts
    // --------------------------------------------------------

    for (x = [-support_offset_x, support_offset_x])
    {
        for (y = [-support_offset_y, support_offset_y])
        {
            translate([x, y, 0])
                support();
        }
    }


    // --------------------------------------------------------
    // Outer frame
    // --------------------------------------------------------

    difference()
    {
        union()
        {
            // Rectangular frame block
            translate([0, 0, -frame_height / 2])
                cube(
                    [outer_length, outer_width, frame_height],
                    center = true
                );

            // Fillet only along the outer edge
            translate([
                -outer_length / 2,
                -outer_width / 2,
                0
            ])
                mirror([0, 0, 1])
                    cube_fillet_outside(
                        outer_length,
                        outer_width,
                        fillet_radius
                    );
        }

        // Central opening; this keeps the inner edge sharp
        translate([0, 0, -frame_height / 2])
            cube(
                [
                    nanolength,
                    nanowidth,
                    frame_height + 0.1
                ],
                center = true
            );

        // Four mounting holes
        for (x = [-hole_offset_x, hole_offset_x])
        {
            for (y = [-hole_offset_y, hole_offset_y])
            {
                translate([x, y, -frame_height / 2])
                    cylinder(
                        h = frame_height
                            + 2 * fillet_radius
                            + 0.2,
                        d = hole_diameter,
                        center = true
                    );
            }
        }
    }
}

difference(){
    difference(){
        mirror([180,0,0]) union(){
                lcd1602holes();
                displayhole();
                translate([20,-32,0]){
                    nanomount();
                }
                translate([-15,-32,0]){
                    buzzermount();
                }
                translate([-35,-32,0]){
                    encodermount();
                }

                color("cyan") translate([0,-12,1]){
                    cube([90,65,2],center=true);
                    translate([0,0,-14]) 
                    difference(){
                        cube([90+4,65+4,30],center=true);
                        cube([90,65,30.01],center=true);
                    }
                }
            }

            mirror([180,0,0]) union(){
                lcd1602();
                displayhole();
                translate([20,-32,0]){
                    nano();
                }
                translate([-15,-32,0]){
                    buzzer();
                }
                // Translate([0,-56,0]){
                translate([-35,-32,0]){
                    color("red") encoderswitch();
                }

            }
    }
    rotate([0,90,0]) translate([15,-10,-40]) cylinder(h=20,d=6.2,center=true); // Hole for 3.5 mm jack
}
