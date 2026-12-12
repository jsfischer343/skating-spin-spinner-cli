#include "spinchecker.hh"

SpinChecker::~SpinChecker()
{
    if(returnInfo!=nullptr)
    {
        delete returnInfo;
        returnInfo=nullptr;
    }
}
void SpinChecker::checkSpin(const Spin& s, const AdultRuleFlags& a)
{
    //Reset temp values
    testSpin = s;
    adultRuleFlags = a;
    if(returnInfo!=nullptr)
        delete returnInfo;
    returnInfo = new ReturnInfo();
    tempSpinInfo = TempSpinInfo(); //only used privately, so stack is better rather than creating a pointer?

    //if 2ft spin then just return, since no levels or variations are allowed
    //Also note that there is no need to do any additional validation since toCodeFromString will check that the 2FtUSp matches exactly
    if(testSpin.baseType=='2')
    {
        if(!adultRuleFlags.bronze)
        {
            returnInfo->reasons.insert(twoFootOnlyOnBronze);
            returnInfo->noValue = true;
        }
        return;
    }

    basicSanityChecks();
    if(testSpin.baseType=='k')
        checkSpinCombo();
    else
        checkSpinInOnePosition();
}
void SpinChecker::basicSanityChecks()
{
    if(testSpin.features.allThreeBasicPositionsAnywhere && testSpin.features.cleanChangeFootSpin)
    {
        std::cerr << "Invalid spin object: can't have allThreeBasicPositionsAnywhere and cleanChangeFootSpin on same spin" << std::endl;
        exit(1);
    }
    if(testSpin.isChangeFoot)
    {
        if(testSpin.spinSegments.at(1).features.allThreeBasicPositionsOnSecondFoot && (testSpin.features.allThreeBasicPositionsAnywhere||testSpin.features.cleanChangeFootSpin))
        {
            std::cerr << "Invalid spin logic: can't have all three basic positions on second foot and clean basic positions feature(s)" << std::endl;
            exit(1);
        }
    }

    //2ft spin checks: not necessary because toSpinFromCode only accepts a very specific string for 2ft spins
}
void SpinChecker::checkSpinCombo()
{
    if(!checkSpinCombo_checkPositions()) //check that combo spin has all three positions (camel, sit, upright/layback)
        return; //No need to check spin levels if spin is invalid
    checkLevels();
    if(adultRuleFlags.bronze)
        adultBronzeCombo();
}
bool SpinChecker::checkSpinCombo_checkPositions()
{
    bool hasCamel = false;
    bool hasSit = false;
    bool hasUpright = false;
    bool hasLayback = false;
    for(size_t i=0;i<testSpin.spinSegments.size();i++)
    {
        for(size_t j=0;j<testSpin.spinSegments.at(i).spinPositions.size();j++)
        {
            if(testSpin.spinSegments.at(i).spinPositions.at(j).position=='c')
                hasCamel = true;
            else if(testSpin.spinSegments.at(i).spinPositions.at(j).position=='s')
                hasSit = true;
            else if(testSpin.spinSegments.at(i).spinPositions.at(j).position=='u')
                hasUpright = true;
            else if(testSpin.spinSegments.at(i).spinPositions.at(j).position=='l')
                hasLayback = true;
        }
    }
    if(!hasCamel)
    {
        returnInfo->noValue = true;
        returnInfo->reasons.insert(missingCamel);
    }
    if(!hasSit)
    {
        returnInfo->noValue = true;
        returnInfo->reasons.insert(missingSit);
    }
    if(!hasUpright && !hasLayback)
    {
        returnInfo->noValue = true;
        returnInfo->reasons.insert(missingUpright);
    }
    if(returnInfo->noValue==true)
        return false;
    return true;
}
void SpinChecker::checkLevels()
{
    //Global spin features
    if(testSpin.features.difficultEntrance&&testSpin.features.difficultExit)
    {
        if(!testSpin.isFlying)
        {
            tempSpinInfo.difficultEntrance = true;
            incrementLevel();
            returnInfo->reasons.insert(difficultEntranceExit);
        }
        else
        {
            tempSpinInfo.difficultEntrance = true;
            tempSpinInfo.difficultExit = true;
            incrementLevel();
            incrementLevel();
        }
    }
    else if(testSpin.features.difficultEntrance)
    {
        tempSpinInfo.difficultEntrance = true;
        incrementLevel();
    }
    else if(testSpin.features.difficultExit)
    {
        tempSpinInfo.difficultExit = true;
        incrementLevel();
    }

    //Spin Features
    if(testSpin.isChangeFoot)
    {
        //change foot by jump
        if(testSpin.features.changeFootByJump)
        {
            SpinPosition* firstPositionSecondSegment = &testSpin.spinSegments.at(1).spinPositions.at(0);
            if(firstPositionSecondSegment->position=='c'||firstPositionSecondSegment->position=='s')
            {
                tempSpinInfo.changeFootByJump = true;
                incrementLevel();
            }
            else
                returnInfo->reasons.insert(changeByJumpWrongPosition);
        }
        //change direction flag
        if(testSpin.changeDirectionFlag)
        {
            SpinPosition* lastPositionOnFirstSegment = &testSpin.spinSegments.at(0).spinPositions.at(testSpin.spinSegments.at(0).spinPositions.size()-1);
            SpinPosition* firstPositionOnSecondSegment = &testSpin.spinSegments.at(1).spinPositions.at(0);
            if(adultRuleFlags.bronze && testSpin.baseType!='u') //only CUpSp can have change direction feature as of (2026-27 rules)
                returnInfo->reasons.insert(changeDirectionMustBeCUpSpAdultBronze);
            else if(adultRuleFlags.gold || adultRuleFlags.silver) //adult doesn't need DV on upright position for change of direction to count
            {
                if(lastPositionOnFirstSegment->position=='l'||firstPositionOnSecondSegment->position=='l') //change of direction doesn't count on laybacks in adult gold down
                    returnInfo->reasons.insert(noChangeDirectionAdultGoldBronze);
                else
                {
                    tempSpinInfo.changeOfDirection = true;
                    incrementLevel();
                }
            }
            //check for difficult variation included in upright spin (needed for change of direction feature to count)
            else
            {
                bool validChangeOfDirection = false;
                if(lastPositionOnFirstSegment->position=='u')
                {
                    if(lastPositionOnFirstSegment->hasAnyVariation()==true)
                    {
                        if(firstPositionOnSecondSegment->position=='u')
                        {
                            if(firstPositionOnSecondSegment->hasAnyVariation()==true)
                                validChangeOfDirection = true;
                            else
                                validChangeOfDirection = false;
                        }
                        else
                            validChangeOfDirection = true;
                    }
                    else
                        validChangeOfDirection = false;
                }
                else
                    validChangeOfDirection = true;

                if(validChangeOfDirection)
                {
                    tempSpinInfo.changeOfDirection = true;
                    incrementLevel();
                }
                else
                    returnInfo->reasons.insert(changeDirectionTooEasy);
            }
        }

        //all three basic positions on second foot (adult only)
        if(testSpin.spinSegments.at(1).features.allThreeBasicPositionsOnSecondFoot)
        {
            if(adultRuleFlags.active)
            {
                if(!(adultRuleFlags.silver||adultRuleFlags.bronze))
                {
                    tempSpinInfo.bulletsOnSecondSide++;
                    incrementLevel();
                }
            }
            else
                returnInfo->reasons.insert(noThreeBasicPositionsOnSecondFootFeatureForStandard);
        }
    }

    //adult only
    //clean change foot spin
    if(testSpin.features.cleanChangeFootSpin)
    {
        if(adultRuleFlags.active)
        {
            if(adultRuleFlags.bronze && testSpin.isFlying)
                returnInfo->reasons.insert(adultBronzeNoFlyOnChangeFootAdultFeature);
            else {
                tempSpinInfo.cleanChangeFootSpin = true;
                incrementLevel();
            }
        }
        else
            returnInfo->reasons.insert(noCleanChangeFootSpinFeatureForStandard);
    }
    //all three basic positions anywhere
    if(testSpin.features.allThreeBasicPositionsAnywhere)
    {
        if(adultRuleFlags.silver) //Also applies to adult bronze, but this is already handled due to adultBronzeCombo();
        {
            tempSpinInfo.allThreeBasicPositionsAnywhere = true;
            incrementLevel();
        }
        else
        {
            returnInfo->reasons.insert(threeCleanOnlyGoldBelow);
        }
    }
    //


    //Position/Segment Features & DVs:
    // 1. difficult variations
    // 3. jump within a spin without changing feet
    // 4. difficult change of position on the same foot
    // 7. clear change of edge in sit (see stipulations)
    // 9. Clear increase of speed (see stipulations)
    // 10. At least 8 rev without changes in position/variation, foot or edge (see stipulations)
    // 11. difficult blade feature in camel, sit layback, biellmann, or difficult variation of upright position
    // 13. windmills 3x (camel only)
    // layback only:
    // 14. one clear change of position backwards-sideways or reverse (No implementation needed. Just count both backwards and sideways variations towards level total)
    // 15. Biellmann position after Layback spin (is implementation needed??)

    SpinPosition* currentPosition;

    for(size_t i=0;i<testSpin.spinSegments.size();i++)
    {
        //difficult change of position
        if(testSpin.spinSegments.at(i).features.difficultChangeOfPosition)
        {
            if(tempSpinInfo.difficultChangeOfPosition)
                returnInfo->reasons.insert(doubleDifficultPositionChange);
            else
            {
                tempSpinInfo.difficultChangeOfPosition = true;
                if(i==0)
                    tempSpinInfo.bulletsOnFirstSide++;
                else
                    tempSpinInfo.bulletsOnSecondSide++;
                incrementLevel();
            }
        }
        for(size_t j=0;j<testSpin.spinSegments.at(i).spinPositions.size();j++)
        {
            currentPosition = &testSpin.spinSegments.at(i).spinPositions.at(j);

            //1. DVs
            if(!currentPosition->variations.empty())
            {
                if(tempSpinInfo.difficultVariations==2 && adultRuleFlags.intermediate_novice == false && adultRuleFlags.gold == false)
                {
                    returnInfo->reasons.insert(excessDV);
                    break;
                }
                std::vector<char> validVariations;
                int positionIndexTemp;
                if(currentPosition->position=='c')
                {
                    positionIndexTemp = TempSpinInfo::camel;
                    validVariations = {'u','f','s'};
                }
                else if(currentPosition->position=='s')
                {
                    positionIndexTemp = TempSpinInfo::sit;
                    validVariations = {'f','b','s'};
                }
                else if(currentPosition->position=='u')
                {
                    positionIndexTemp = TempSpinInfo::upright;
                    validVariations = {'f','s','t','m'};
                }
                else if(currentPosition->position=='l')
                {
                    positionIndexTemp = TempSpinInfo::layback;
                    validVariations = {'s','b','m'};
                }

                for(size_t k=0;k<currentPosition->variations.size();k++)
                {
                    if(tempSpinInfo.difficultVariations==2 && adultRuleFlags.intermediate_novice == false && adultRuleFlags.gold == false)
                    {
                        returnInfo->reasons.insert(excessDV);
                        break;
                    }
                    bool variationDoesntMatchAnyValidVariation = true;
                    for(size_t l=0;l<validVariations.size();l++)
                    {
                        int variationIndexTemp;
                        if(currentPosition->variations.at(k)=='u')
                            variationIndexTemp = TempSpinInfo::up;
                        else if(currentPosition->variations.at(k)=='f')
                            variationIndexTemp = TempSpinInfo::front;
                        else if(currentPosition->variations.at(k)=='b')
                            variationIndexTemp = TempSpinInfo::behind;
                        else if(currentPosition->variations.at(k)=='s')
                            variationIndexTemp = TempSpinInfo::side;
                        else if(currentPosition->variations.at(k)=='m')
                            variationIndexTemp = TempSpinInfo::biellmann;
                        else if(currentPosition->variations.at(k)=='t')
                            variationIndexTemp = TempSpinInfo::straight;
                        else
                            throw;
                        if(currentPosition->variations.at(k)==validVariations.at(l))
                        {
                            variationDoesntMatchAnyValidVariation = false;
                            if(tempSpinInfo.difficultVariationUsed[positionIndexTemp][variationIndexTemp])
                                returnInfo->reasons.insert(repeatedDV);
                            else
                            {
                                tempSpinInfo.difficultVariations++;
                                tempSpinInfo.difficultVariationUsed[positionIndexTemp][variationIndexTemp] = true;
                                if(i==0)
                                    tempSpinInfo.bulletsOnFirstSide++;
                                else
                                    tempSpinInfo.bulletsOnSecondSide++;
                                incrementLevel();
                            }
                            break; //no need to check additional "validVariations" for this iteration just go to next position
                        }
                    }
                    if(variationDoesntMatchAnyValidVariation)
                        returnInfo->reasons.insert(invalidDV);
                }
            }

            //3. Jump within a position
            if(currentPosition->hasFeature('j'))
            {
                if(tempSpinInfo.jumpInSpin)
                    returnInfo->reasons.insert(jumpWithinUsed);
                else
                {
                    tempSpinInfo.jumpInSpin = true;
                    if(i==0)
                        tempSpinInfo.bulletsOnFirstSide++;
                    else
                        tempSpinInfo.bulletsOnSecondSide++;
                    incrementLevel();
                }
            }

            //7. Clear change of edge
            if(currentPosition->hasFeature('c'))
            {
                if(currentPosition->position=='s' && testSpin.spinSegments.at(i).footness=='b')
                    returnInfo->reasons.insert(changeEdgeTooEasySit);
                else if(currentPosition->position=='u' && !currentPosition->hasAnyVariation())
                    returnInfo->reasons.insert(changeEdgeTooEasyUpright);
                else
                {
                    if(tempSpinInfo.changeOfEdge)
                        returnInfo->reasons.insert(changeEdgeUsed);
                    else
                    {
                        tempSpinInfo.changeOfEdge = true;
                        if(i==0)
                            tempSpinInfo.bulletsOnFirstSide++;
                        else
                            tempSpinInfo.bulletsOnSecondSide++;
                        incrementLevel();
                    }
                }
            }

            //9. Clear increase of speed
            if(currentPosition->hasFeature('s'))
            {
                if(currentPosition->position=='u' && !currentPosition->hasAnyVariation())
                    returnInfo->reasons.insert(increaseSpeedTooEasy);
                else
                {
                    if(tempSpinInfo.increaseOfSpeed)
                        returnInfo->reasons.insert(increaseSpeedUsed);
                    else
                    {
                        tempSpinInfo.increaseOfSpeed = true;
                        if(i==0)
                            tempSpinInfo.bulletsOnFirstSide++;
                        else
                            tempSpinInfo.bulletsOnSecondSide++;
                        incrementLevel();
                    }
                    if(currentPosition->position=='u' && currentPosition->hasVariation('t'))
                        returnInfo->reasons.insert(increaseSpeedCrossFootNote);
                }
            }

            //10. 8 revs without change of position or variation
            if(currentPosition->hasFeature('8'))
            {
                if((currentPosition->position=='u'||(currentPosition->position=='s'&&!adultRuleFlags.active)) && !currentPosition->hasAnyVariation())
                    returnInfo->reasons.insert(eightRevsTooEasy);
                else
                {
                    if(tempSpinInfo.revsFeature)
                        returnInfo->reasons.insert(eightRevsUsed);
                    else
                    {
                        tempSpinInfo.revsFeature = true;
                        if(i==0)
                            tempSpinInfo.bulletsOnFirstSide++;
                        else
                            tempSpinInfo.bulletsOnSecondSide++;
                        incrementLevel();
                    }
                }
            }
            //10. (adult gold & down) 5 revs without change of position or variation
            if(currentPosition->hasFeature('5'))
            {
                if(adultRuleFlags.active && !adultRuleFlags.intermediate_novice)
                {
                    if((currentPosition->position=='u') && !currentPosition->hasAnyVariation())
                        returnInfo->reasons.insert(fiveRevsTooEasy);
                    else
                    {
                        if(tempSpinInfo.revsFeature)
                            returnInfo->reasons.insert(fiveRevsUsed);
                        else
                        {
                            tempSpinInfo.revsFeature = true;
                            if(i==0)
                                tempSpinInfo.bulletsOnFirstSide++;
                            else
                                tempSpinInfo.bulletsOnSecondSide++;
                            incrementLevel();
                        }
                    }
                }
                else
                    returnInfo->reasons.insert(fiveRevsOnlyForAdult);
            }

            //11. Difficult blade feature
            if(currentPosition->hasFeature('b'))
            {
                if(currentPosition->position=='u' && !currentPosition->hasAnyVariation())
                    returnInfo->reasons.insert(bladeTooEasy);
                else
                {
                    if(tempSpinInfo.bladeFeature)
                        returnInfo->reasons.insert(bladeUsed);
                    else
                    {
                        tempSpinInfo.bladeFeature = true;
                        if(i==0)
                            tempSpinInfo.bulletsOnFirstSide++;
                        else
                            tempSpinInfo.bulletsOnSecondSide++;
                        incrementLevel();
                    }
                }
            }

            //13. 3 windmills (camel only)
            if(currentPosition->hasFeature('w'))
            {
                if(currentPosition->position!='c')
                    returnInfo->reasons.insert(windmillWrongPosition);
                else
                {
                    if(tempSpinInfo.windmills)
                        returnInfo->reasons.insert(windmillUsed);
                    else
                    {
                        tempSpinInfo.windmills = true;
                        if(i==0)
                            tempSpinInfo.bulletsOnFirstSide++;
                        else
                            tempSpinInfo.bulletsOnSecondSide++;
                        incrementLevel();
                    }
                }
            }
        }
    }
}
void SpinChecker::checkSpinInOnePosition()
{
    if(!checkSpinInOnePosition_checkPositions())
    {
        returnInfo->noValue = true;
        returnInfo->reasons.insert(invalidPositionsSpinOnePosition);
        return; //No need to check spin levels if spin is invalid
    }
    checkLevels();
}
bool SpinChecker::checkSpinInOnePosition_checkPositions()
{
    for(size_t i=0;i<testSpin.spinSegments.size();i++)
    {
        for(size_t j=0;j<testSpin.spinSegments.at(i).spinPositions.size();j++)
        {
            if(testSpin.spinSegments.at(i).spinPositions.at(j).position!=testSpin.baseType)
                return false;
        }
    }
    return true;
}
bool SpinChecker::incrementLevel()
{
    if(adultRuleFlags.active)
    {
        if(adultRuleFlags.gold && returnInfo->verifiedLevel==3)
        {
            returnInfo->reasons.insert(adultGoldLevelMax);
            return false;
        }
        else if(adultRuleFlags.silver && returnInfo->verifiedLevel==2)
        {
            returnInfo->reasons.insert(adultSilverLevelMax);
            return false;
        }
        else if(adultRuleFlags.bronze && returnInfo->verifiedLevel==1)
        {
            returnInfo->reasons.insert(adultBronzeLevelMax);
            return false;
        }
    }
    if(returnInfo->verifiedLevel==3) //Check if spin has required level 4 bullet
    {
        if(tempSpinInfo.difficultExit);
        else if(tempSpinInfo.changeOfEdge);
        else if(tempSpinInfo.changeOfDirection);
        else if(tempSpinInfo.increaseOfSpeed);
        else if(tempSpinInfo.difficultEntrance && testSpin.isFlying);
        else if(tempSpinInfo.windmills);
        else
            return false;
    }
    if(returnInfo->verifiedLevel<4)
    {
        //check spin "bullets" on each side of spin (change foot only)
        if(testSpin.isChangeFoot)
        {
            if(tempSpinInfo.bulletsOnFirstSide>2 && tempSpinInfo.bulletsOnSecondSide<=2)
            {
                returnInfo->reasons.insert(exceed2FeaturesFirst);
                return false;
            }
            else if(tempSpinInfo.bulletsOnFirstSide<=2 && tempSpinInfo.bulletsOnSecondSide>2)
            {
                returnInfo->reasons.insert(exceed2FeaturesSecond);
                return false;
            }
            else if(tempSpinInfo.bulletsOnFirstSide>2 && tempSpinInfo.bulletsOnSecondSide>2)
            {
                returnInfo->reasons.insert(exceed2FeaturesBoth);
                return false;
            }
        }
        returnInfo->verifiedLevel++;
        return true;
    }
    return false;
}
void SpinChecker::adultBronzeCombo()
{
    returnInfo->verifiedLevel=0;
    returnInfo->reasons.clear();

    //Check that all three basic positions anywhere is the only bullet
    bool otherBulletExists = true;
    if(tempSpinInfo.difficultExit);
    else if(tempSpinInfo.difficultEntrance);
    else if(tempSpinInfo.changeFootByJump);
    else if(tempSpinInfo.changeOfDirection);
    else if(tempSpinInfo.difficultVariations>0);
    else if(tempSpinInfo.jumpInSpin);
    else if(tempSpinInfo.difficultChangeOfPosition);
    else if(tempSpinInfo.changeOfEdge);
    else if(tempSpinInfo.increaseOfSpeed);
    else if(tempSpinInfo.revsFeature);
    else if(tempSpinInfo.bladeFeature);
    else if(tempSpinInfo.windmills);
    else
        otherBulletExists = false;
    if(otherBulletExists)
        returnInfo->reasons.insert(adultBronzeComboWarn);

    if(testSpin.features.allThreeBasicPositionsAnywhere)
    {
        tempSpinInfo.allThreeBasicPositionsAnywhere = true;
        returnInfo->verifiedLevel++;
    }
}
