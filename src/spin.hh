#pragma once
#ifndef SPIN_HH_
#define SPIN_HH_

#include <iostream>
#include <string>
#include <vector>
#include "spinsegment.hh"

class Spin
{
    public:
        //base spin qualities
        char baseType; //camel -> 'c'; sit -> 's'; upright -> 'u'; layback -> 'l'; combo -> 'k'; 2ft -> '2'
        bool isFlying = false;
        bool isChangeFoot = false;
        int level = 0;
        std::vector<SpinSegment> spinSegments; //maximum 2 (for change foot spins)

        //spin features
        typedef struct SpinFeatures {
            bool changeFootByJump = false;
            bool difficultEntrance = false;
            bool difficultExit = false;
            //adult specific:
            bool cleanChangeFootSpin = false; //awarded to second foot, (F)CCSp and (F)CSSp only
            bool allThreeBasicPositionsAnywhere = false; //adult silver & bronze only, for (F)CoSp and (F)CCoSp only
        } SpinFeatures;
        SpinFeatures features;

        //flags
        bool twoVariationsFlag = false; //only the first two difficult variations count towards levels
        bool changeDirectionFlag = false;

        //functions
        bool hasAllPrimaryPositions() const; //for use when validating combo spins
        int getTotalPositions() const;
        bool variationUsed(char positionChar, char variationChar) const; //Sees if a given variation is already used. Useful because the same variation can't be used on the same position type (i.e. camel side twice, sit front twice, ...)
        bool featureUsed(char featureChar) const;
        bool hasTwoVariations() const;
        bool hasDifficultChangeOfPosition() const;

        std::string toCode() const;
        std::string prettyPrint() const;
        static Spin toSpinFromCode(std::string spinString);
        static char identifySpinType(Spin& testSpin); //Note: unable to identify 2ft based on object structure since 2ft is a special case that is predefined.
};

#endif
