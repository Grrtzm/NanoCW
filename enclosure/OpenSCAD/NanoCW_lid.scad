$fn = 96;

use <simple_fillets_v2.scad>

module rounded_rectangle_2d(length, width, radius){
    offset(r = radius)
        square(
            [
                length - 2 * radius,
                width  - 2 * radius
            ],
            center = true
        );
}

module inside_rounded_fillets(
    length,
    width,
    centre_opening_width,
    corner_radius,
    fillet_radius
){
    straight_length_x = length - 2 * corner_radius;
    straight_length_y = width  - 2 * corner_radius;

    corner_x = length / 2 - corner_radius;
    corner_y = width  / 2 - corner_radius;

    // Fillet along the inner top edge
    translate([
        -straight_length_x / 2,
        width / 2,
        0
    ])
        mirror([0, 0, 1])
            linear_fillet(
                straight_length_x,
                fillet_radius
            );

    // Fillet along the inner bottom edge
    translate([
        straight_length_x / 2,
        -width / 2,
        0
    ])
        rotate([0, 0, 180])
            mirror([0, 0, 1])
                linear_fillet(
                    straight_length_x,
                    fillet_radius
                );

    // Fillet along the inner right edge
    translate([
        length / 2,
        -straight_length_y / 2,
        0
    ])
        rotate([0, 0, 90])
            mirror([0, 0, 1])
                linear_fillet(
                    straight_length_y,
                    fillet_radius
                );

    // Fillet along the inner left edge
    translate([
        -length / 2,
        straight_length_y / 2,
        0
    ])
        rotate([0, 0, -90])
            mirror([0, 0, 1])
                linear_fillet(
                    straight_length_y,
                    fillet_radius
                );

    // Rounded inner top-right corner
    intersection(){
        translate([corner_x, corner_y, 0])
            mirror([0, 0, 1])
                cylinder_fillet_inside(
                    corner_radius,
                    fillet_radius
                );

        translate([corner_x, corner_y, -fillet_radius])
            cube(
                [
                    corner_radius + fillet_radius,
                    corner_radius + fillet_radius,
                    2 * fillet_radius
                ]
            );
    }

    // Rounded inner top-left corner
    intersection(){
        translate([-corner_x, corner_y, 0])
            mirror([0, 0, 1])
                cylinder_fillet_inside(
                    corner_radius,
                    fillet_radius
                );

        translate([
            -corner_x - corner_radius - fillet_radius,
            corner_y,
            -fillet_radius
        ])
            cube(
                [
                    corner_radius + fillet_radius,
                    corner_radius + fillet_radius,
                    2 * fillet_radius
                ]
            );
    }

    // Rounded inner bottom-left corner
    intersection(){
        translate([-corner_x, -corner_y, 0])
            mirror([0, 0, 1])
                cylinder_fillet_inside(
                    corner_radius,
                    fillet_radius
                );

        translate([
            -corner_x - corner_radius - fillet_radius,
            -corner_y - corner_radius - fillet_radius,
            -fillet_radius
        ])
            cube(
                [
                    corner_radius + fillet_radius,
                    corner_radius + fillet_radius,
                    2 * fillet_radius
                ]
            );
    }

    // Rounded inner bottom-right corner
    intersection(){
        translate([corner_x, -corner_y, 0])
            mirror([0, 0, 1])
                cylinder_fillet_inside(
                    corner_radius,
                    fillet_radius
                );

        translate([
            corner_x,
            -corner_y - corner_radius - fillet_radius,
            -fillet_radius
        ])
            cube([
                    corner_radius + fillet_radius,
                    corner_radius + fillet_radius,
                    2 * fillet_radius
                ]
            );
    }

    // Fillet on the short left wall
    translate([
        2+straight_length_x/2,
        straight_length_y/2,
        0
    ])
    rotate([0,0,-90])
    mirror([0,0,1])
        linear_fillet(
            straight_length_y,
            fillet_radius
        );
       
    // Fillet on the short right wall
    translate([
        -(2+straight_length_x/2),
        -(straight_length_y/2),
        0
    ])
    rotate([0,0,90])
    mirror([0,0,1])
        linear_fillet(
            straight_length_y,
            fillet_radius
        );
}

module enclosure_part(){
    // Base plate
    outer_length   = 90+4;
    outer_width    = 65+4;
    base_thickness = 2;

    // Raised edge
    edge_inset     = 2.1;
    wall_thickness = 2;
    wall_height    = 10;

    // Central cut-out
    centre_opening_width = 40;

    // Rounded corners
    outer_corner_radius = 4;
    inner_corner_radius = 2;
    fillet_radius       = 1.5;

    wall_outer_length = outer_length - 2 * edge_inset;
    wall_outer_width  = outer_width  - 2 * edge_inset;

    wall_inner_length =
        wall_outer_length - 2 * wall_thickness;

    wall_inner_width =
        wall_outer_width - 2 * wall_thickness;

    // Bottom side of the base plate
    base_bottom_z = -base_thickness / 2;

    color("cyan")
    difference(){
        union(){
            // Base plate
            cube([
                    outer_length,
                    outer_width,
                    base_thickness
                ],
                center = true
            );

            // Raised edge with rounded inner
            // and outer corners
            translate([0, 0, base_bottom_z - wall_height])
                linear_extrude(height = wall_height)
                    difference(){
                        rounded_rectangle_2d(
                            wall_outer_length,
                            wall_outer_width,
                            outer_corner_radius
                        );

                        rounded_rectangle_2d(
                            wall_inner_length,
                            wall_inner_width,
                            inner_corner_radius
                        );
                    }

            // Fillets positioned exactly between the base plate
            // and the inner sides of the walls
            translate([0, 0, base_bottom_z])
                inside_rounded_fillets(
                    wall_inner_length,
                    wall_inner_width,
                    centre_opening_width,
                    inner_corner_radius,
                    fillet_radius
                );
        }

        // Central opening as in the original code
        translate([0, 0, base_bottom_z - wall_height / 2])
            cube([
                    outer_length + 2,
                    centre_opening_width,
                    wall_height // + 2 * fillet_radius + 0.1
                ],
                center = true
            );
    }
}

enclosure_part();
