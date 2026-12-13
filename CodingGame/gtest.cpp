#include <gtest/gtest.h>
#include "raylib.h"
#include "entity.h"

TEST(Body, CalculatesDistanceBetweenCenters) {
    Body player(BLUE);
    player.w_ = 2;
    player.h_ = 2;

    Body box(RED);
    box.x_ = 3;
    box.y_ = 4;
    box.w_ = 2;
    box.h_ = 2;

    box.calculateDistanceToPlayer(player);

    EXPECT_FLOAT_EQ(box.distanceToPlayer_, 5.0f);
}

TEST(Body, SortsByDistanceToPlayer) {
    Body nearBody(BLUE);
    Body farBody(RED);
    nearBody.distanceToPlayer_ = 3.0f;
    farBody.distanceToPlayer_ = 5.0f;

    EXPECT_TRUE(nearBody < farBody);
    EXPECT_FALSE(farBody < nearBody);
}

