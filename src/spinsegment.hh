#pragma once
#ifndef SPINSEGMENT_HH_
#define SPINSEGMENT_HH_

#define DEFAULT_DIRECTION 'r'

#include <iostream>
#include <vector>
#include "spinposition.hh"

class SpinSegment
{
    public:
        /* Valid Settings
         * direction: ccw -> 'r'; cw -> 'l'
         * footness: backspin -> 'b'; forwardspin -> 'f'
         */
        char direction = DEFAULT_DIRECTION; //rotational direction: ccw -> 'r', cw -> 'l'
        char footness = -1; //footness: spinning on dominant (backspin) or non-dominant (forwardspin) foot (depends on rotational direction)
        std::vector<SpinPosition> spinPositions = {};

        //segment specific features
        typedef struct SpinSegmentFeatures{
            bool difficultChangeOfPosition = false; //sit or upright to camel spin
            //adult specific:
            bool allThreeBasicPositionsOnSecondFoot = false;
        } SpinSegmentFeatures;
        SpinSegmentFeatures features;


        //functions
        SpinSegment(bool direction, char footness);

        void swapDirection();
        void swapFootness();

        std::vector<char> getUsedPositions() const;
        int getBulletCount() const; //Difficult variations + features + other. Needed because there is a maximum of 2 bullets per foot in change foot spins.
        int getVariationCount() const;
        bool hasDifficultChangeOfPosition() const;
        bool hasAllPrimaryPositions() const;

        std::string getDirectionString() const;
        std::string getFootnessString() const;

        std::string toCode() const;
        std::string prettyPrint() const;
        static SpinSegment toSpinSegmentFromCode(std::string segmentString);
        static bool hasDifficultChangeOfPosition(SpinSegment& testSegment);
};
#endif
