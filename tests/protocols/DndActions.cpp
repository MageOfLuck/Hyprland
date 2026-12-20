#include <protocols/core/DndActions.hpp>
#include <gtest/gtest.h>

TEST(DndActions, RespectsDestinationPreference) {
    using namespace DndActions;
    EXPECT_EQ(chooseAction(COPY | MOVE, COPY | MOVE, COPY), COPY);
    EXPECT_EQ(chooseAction(COPY | MOVE, COPY | MOVE, MOVE), MOVE);
    EXPECT_EQ(chooseAction(COPY | MOVE | ASK, COPY | ASK, ASK), ASK);
    EXPECT_EQ(chooseAction(COPY | MOVE | ASK, COPY, COPY), COPY);
}

TEST(DndActions, FallsBackToCommonAction) {
    using namespace DndActions;
    EXPECT_EQ(chooseAction(COPY, COPY | MOVE, MOVE), COPY);
    EXPECT_EQ(chooseAction(COPY | MOVE, COPY | MOVE, NONE), MOVE);
    EXPECT_EQ(chooseAction(ASK, ASK | COPY, COPY), ASK);
}

TEST(DndActions, RejectsIncompatibleOffers) {
    using namespace DndActions;
    EXPECT_EQ(chooseAction(MOVE, COPY, COPY), NONE);
    EXPECT_EQ(chooseAction(MOVE | COPY, NONE, NONE), NONE);
    EXPECT_EQ(chooseAction(NONE, MOVE | COPY, MOVE), NONE);
}

TEST(DndActions, KeyboardOverrides) {
    using namespace DndActions;
    EXPECT_EQ(chooseAction(3, 3, MOVE, true, false), COPY);
    EXPECT_EQ(chooseAction(3, 3, COPY, false, true), MOVE);
    EXPECT_EQ(chooseAction(3, 3, MOVE, false, false), MOVE);
    EXPECT_EQ(chooseAction(3, 0, MOVE, true, false), NONE);
    EXPECT_EQ(chooseAction(COPY, 3, MOVE, false, true), COPY);
}
