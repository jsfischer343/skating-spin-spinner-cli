#pragma once
#ifndef SPINCHECKER_HH_
#define SPINCHECKER_HH_

#include <set>
#include "spinspinner.hh"
#include "spin.hh"

//Checks spins to see if they will get their intended level
//Notes:
// 1. Assumes Spin object was constructed from valid spinCode (i.e. no weird impossible object states)
// 2. Focuses on validating that the spin will achieve the desired level (desired level -> testSpin.level)
// 3. If there is a mismatch it will return a non-empty string explaining why


class SpinChecker {
    public:
        static constexpr const char* reasonsList[] = {
            //Required positions
            "Combo missing camel position",
            "Combo missing sit position",
            "Combo missing upright position",
            "Invalid positions included in spin in one position",
            //General reasons
            "More than 2 features or difficult variations on first segment of spin.",
            "More than 2 features or difficult variations on second segment of spin.",
            "More than 2 features or difficult variations on both segments of spin.",
            "Exceeding 4 total features or difficult variations.",
            //Change foot by jump
            "Change of foot by jump must be into camel or sit to count.",
            //Difficult entrance/exit
            "Can't have difficult entrance and exit in same spin",
            //Change of direction
            "Change of direction feature must occur on sit, camel, layback, or difficult variation of upright",
            //Difficult change of position
            "Difficult change of position only counted once.",
            //DVs
            "Can't use more than 2 difficult variations in a spin for levels.",
            "Repeated variation used in spin.",
            "Invalid variation for this position.",
            //Jump in spin
            "Jump within spin feature already used.",
            //Change of edge
            "Change of edge feature only counts for backwards inside to forward outside.",
            "Change of edge feature only counts on upright if the upright has a difficult variation.",
            "Change of edge feature already used.",
            //Increase of speed
            "Increase of speed feature only counts on upright if the upright has a difficult variation.",
            "Increase of speed feature already used.",
            "Note: increase of speed will not count for crossfoot spin.",
            //Eight revs
            "Eight revolutions feature only counts on upright and sit if it is done in a difficult variation.",
            "Eight revolutions feature already used.",
            //Blade feature
            "Blade feature only counts on upright if the upright has a difficult variation.",
            "Blade feature already used.",
            //Windmills
            "Windmills only apply to camel position.",
            "Windmill feature already used.",
            //Adult
            "Two foot spin only applies to adult bronze.",
            "Only feature that counts toward level in Adult Bronze combo spins is all three basic positions.",
            "Clean change foot adult feature doesn't count on flying spins for Adult Bronze.",
            "No change of direction feature on layback for Adult Bronze-Gold.",
            "In Adult Bronze change of direction feature only counts on CUpSp",
            "Clean basic positions on change of foot spin doesn't count for a level when using standard rules.",
            "Three clean basic positions on second foot doesn't count for a level when using standard rules.",
            "Three clean basic positions anywhere doesn't count for a level for Adult Gold and up.",
            "Five revolutions feature doesn't count on basic upright position.",
            "Five revolutions feature already used in spin.",
            "Five revolutions feature only for Adult Gold and below",
            "Max spin level for Adult Gold is 3",
            "Max spin level for Adult Silver is 2",
            "Max spin level for Adult Bronze is 1"
        };
        enum {
            //Required positions
            missingCamel,
            missingSit,
            missingUpright,
            invalidPositionsSpinOnePosition,
            //General reasons
            exceed2FeaturesFirst,
            exceed2FeaturesSecond,
            exceed2FeaturesBoth,
            exceed4Features,
            //Change foot by jump
            changeByJumpWrongPosition,
            //Difficult entrance/exit
            difficultEntranceExit,
            //Change of direction
            changeDirectionTooEasy,
            //Difficult change of position
            doubleDifficultPositionChange,
            //DVs
            excessDV,
            repeatedDV,
            invalidDV,
            //Jump in spin
            jumpWithinUsed,
            //Change of edge
            changeEdgeTooEasySit,
            changeEdgeTooEasyUpright,
            changeEdgeUsed,
            //Increase of speed
            increaseSpeedTooEasy,
            increaseSpeedUsed,
            increaseSpeedCrossFootNote,
            //Eight revs
            eightRevsTooEasy,
            eightRevsUsed,
            //Blade feature
            bladeTooEasy,
            bladeUsed,
            //Windmills
            windmillWrongPosition,
            windmillUsed,
            //Adult
            twoFootOnlyOnBronze,
            adultBronzeComboWarn,
            adultBronzeNoFlyOnChangeFootAdultFeature,
            noChangeDirectionAdultGoldBronze,
            changeDirectionMustBeCUpSpAdultBronze,
            noCleanChangeFootSpinFeatureForStandard,
            noThreeBasicPositionsOnSecondFootFeatureForStandard,
            threeCleanOnlyGoldBelow,
            fiveRevsTooEasy,
            fiveRevsUsed,
            fiveRevsOnlyForAdult,
            adultGoldLevelMax,
            adultSilverLevelMax,
            adultBronzeLevelMax
        };

        ~SpinChecker();
        class ReturnInfo {
            public:
                bool noValue = false; //set to true if the spin won't get any value
                int verifiedLevel = 0; //actual level assigned by SpinChecker
                std::set<int> reasons; //reason indexes for all conflicts with spin that resulted in the given level
        };
        ReturnInfo* returnInfo = nullptr; //stores return info for the last spin processed by function "checkSpin"

        void checkSpin(const Spin& s, const AdultRuleFlags& a);

    private:
        Spin testSpin;
        AdultRuleFlags adultRuleFlags;
        class TempSpinInfo {
            //Note: If a value is true in this class it implies that Spin Checker has verified it as counting towards the spin's level.
            public:
                bool difficultEntrance = false; //Note that if both entrance and exit are true then the spin must be a flying spin (difficult fly counts as a different bullet)
                bool difficultExit = false;
                bool allThreeBasicPositionsAnywhere = false;
                bool cleanChangeFootSpin = false;
                bool changeFootByJump = false;
                bool changeOfDirection = false;
                size_t bulletsOnFirstSide = 0;
                size_t bulletsOnSecondSide = 0;

                size_t difficultVariations = 0;
                bool difficultVariationUsed[4][6]{};
                enum {
                    camel,
                    sit,
                    upright,
                    layback
                };
                enum {
                    up,         //camel
                    front,      //camel, sit, upright
                    behind,     //sit
                    side,       //camel, sit, upright, layback
                    biellmann,  //upright, layback
                    straight    //upright
                };
                bool jumpInSpin = false;
                bool difficultChangeOfPosition = false;
                bool changeOfEdge = false;
                bool increaseOfSpeed = false;
                bool revsFeature = false;
                bool bladeFeature = false;
                bool windmills = false;
                //bool biellmannAfterLayback = false; ?
        }; //used to keep track of temporary information used to verify spin. Variables in here are likely used by multiple class functions, making it easier to store them at the class level.
        TempSpinInfo tempSpinInfo;

        void basicSanityChecks();
        void checkSpinCombo();
            bool checkSpinCombo_checkPositions();
        void checkSpinInOnePosition();
            bool checkSpinInOnePosition_checkPositions();
        void checkLevels();
        bool incrementLevel();

        void adultBronzeCombo();
};

#endif
