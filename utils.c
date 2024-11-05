#include <math.h>
#include "cprocessing.h"

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y)
{
	if (area_center_x + (area_width / 2) > click_x && click_x > area_center_x - (area_width / 2) && area_center_y + (area_height / 2) > click_y && click_y > area_center_y - (area_height / 2)) {
		return 1;
	}
	else {
		return 0;
	}
}

int IsCircleClicked(float circle_center_x, float circle_center_y, float diameter, float click_x, float click_y)
{
	if (circle_center_x + (diameter / 2) > click_x && click_x > circle_center_x - (diameter / 2) && circle_center_y + (diameter / 2) > click_y && click_y > circle_center_y - (diameter / 2)) {
		return 1;
	}
	else {
		return 0;
	}
}

int AreCirclesIntersecting(float c1_x, float c1_y, float r1, float c2_x, float c2_y, float r2)
{
	// Calculate the distance between the centers of the two circles
	float dx = c2_x - c1_x;
	float dy = c2_y - c1_y;
	float distance = sqrtf(dx * dx + dy * dy);

	// Check if the distance is less than or equal to the sum of the radii
	if (distance <= (r1 + r2))
	{
		return 1;  // Circles are intersecting
	}
	else
	{
		return 0;  // Circles are not intersecting
	}
}