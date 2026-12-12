#include "spin.hh"

bool Spin::hasAllPrimaryPositions() const
{
    bool hasCamel = false;
    bool hasSit = false;
    bool hasUpright = false;
    bool hasLayback = false;
    for(size_t i=0;i<spinSegments.size();i++)
    {
        for(size_t j=0;j<spinSegments.at(i).spinPositions.size();j++)
        {
            if(spinSegments.at(i).spinPositions.at(j).position=='c')
                hasCamel = true;
            else if(spinSegments.at(i).spinPositions.at(j).position=='s')
                hasSit = true;
            else if(spinSegments.at(i).spinPositions.at(j).position=='u')
                hasUpright = true;
            else if(spinSegments.at(i).spinPositions.at(j).position=='l')
                hasLayback = true;
        }
    }
    if(hasCamel && hasSit && (hasUpright||hasLayback))
        return true;
    return false;
}
int Spin::getTotalPositions() const
{
    int sum = 0;
    for(size_t i=0;i<spinSegments.size();i++)
    {
        sum += spinSegments.at(i).spinPositions.size();
    }
    return sum;
}
bool Spin::variationUsed(char positionChar, char variationChar) const
{
    for(size_t i=0;i<spinSegments.size();i++)
    {
        for(size_t j=0;j<spinSegments.at(i).spinPositions.size();j++)
        {
            for(size_t k=0;k<spinSegments.at(i).spinPositions.at(j).variations.size();k++)
            {
                if(spinSegments.at(i).spinPositions.at(j).position==positionChar && spinSegments.at(i).spinPositions.at(j).variations.at(k)==variationChar)
                    return true;
            }
        }
    }
    return false;
}
bool Spin::featureUsed(char featureChar) const
{
    for(size_t i=0;i<spinSegments.size();i++)
    {
        for(size_t j=0;j<spinSegments.at(i).spinPositions.size();j++)
        {
            for(size_t k=0;k<spinSegments.at(i).spinPositions.at(j).features.size();k++)
            {
                if(spinSegments.at(i).spinPositions.at(j).features.at(k)==featureChar)
                    return true;
            }
        }
    }
    return false;
}
bool Spin::hasTwoVariations() const
{
    int variationCount = 0;
    for(size_t i=0;i<spinSegments.size();i++)
    {
        for(size_t j=0;j<spinSegments.at(i).spinPositions.size();j++)
        {
            variationCount += spinSegments.at(i).spinPositions.at(j).variations.size();
        }
    }
    if(variationCount>=2)
        return true;
    return false;
}
bool Spin::hasDifficultChangeOfPosition() const
{
    for(size_t i=0;i<this->spinSegments.size();i++)
    {
        if(this->spinSegments.at(i).hasDifficultChangeOfPosition())
            return true;
    }
    return false;
}
std::string Spin::toCode() const
{
    std::string resultString = "";
    //level
    resultString += "L"+std::to_string(this->level)+":";
    if(this->baseType=='2')
    {
        if(this->spinSegments.at(0).direction=='r')
            resultString+="cc";
        else
            resultString+="c";
        resultString+="[2FtUSp]";
    }
    else
    {
        //flying modifier
        if(this->isFlying)
            resultString += "F";

        //first segment
        resultString += this->spinSegments.at(0).toCode();

        if(this->spinSegments.size()>1)
        {
            //transition
            if(this->features.changeFootByJump)
                resultString += "-j-";
            else
                resultString += "+";

            //second segment
            resultString += this->spinSegments.at(1).toCode();

            //any remaining segments?
            for(size_t i=2;i<spinSegments.size();i++)
            {
                resultString += this->spinSegments.at(i).toCode();
            }
        }

        //final modifiers
        if(this->features.difficultEntrance)
            resultString += "DE";
        if(this->features.difficultExit)
            resultString += "DX";

        //adult specific features
        if(this->features.cleanChangeFootSpin||this->features.allThreeBasicPositionsAnywhere)
            resultString += "CBP";
        else if(this->isChangeFoot)
        {
            if(this->spinSegments.at(1).features.allThreeBasicPositionsOnSecondFoot)
                resultString += "CBP2F";
        }
    }

    return resultString;
}
std::string Spin::prettyPrint() const
{
    std::string resultString = "";
    //level
    resultString += "Level "+std::to_string(this->level)+": ";
    if(this->baseType=='2')
    {
        if(this->spinSegments.at(0).direction=='r')
            resultString+="(ccw)";
        else
            resultString+="(cc)";
        resultString+="[ 2 foot upright ]";
    }
    else
    {
        //flying modifier
        if(this->isFlying)
            resultString += "flying ";

        //first segment
        resultString += this->spinSegments.at(0).prettyPrint();

        if(this->spinSegments.size()>1)
        {
            //transition
            if(this->features.changeFootByJump)
                resultString += " --jump-- ";
            else
                resultString += " + ";

            //second segment
            resultString += this->spinSegments.at(1).prettyPrint();

            //any remaining segments?
            for(size_t i=2;i<spinSegments.size();i++)
            {
                resultString += this->spinSegments.at(i).prettyPrint();
            }
        }

        //final modifiers
        if(this->features.difficultEntrance && this->features.difficultExit)
            resultString += " with difficult entrance & exit";
        else
        {
            if(this->features.difficultEntrance)
                resultString += " with difficult entrance";
            if(this->features.difficultExit)
                resultString += " with difficult exit";
        }

        //adult specific features
        if(this->features.cleanChangeFootSpin||this->features.allThreeBasicPositionsAnywhere)
            resultString += " with clean basic positions";
        else if(this->isChangeFoot)
        {
            if(this->spinSegments.at(1).features.allThreeBasicPositionsOnSecondFoot)
                resultString += " with clean basic positions all on second foot";
        }
    }

    return resultString;
}
Spin Spin::toSpinFromCode(std::string spinString)
{
    Spin resultSpin = Spin();
    //check for 2ft spin special exception
    if(spinString=="L0:cc[2FtUSp]"||spinString=="L0:c[2FtUSp]")
    {
        resultSpin.baseType = '2';
        return resultSpin;
    }


    size_t index = 0;
    //level
    if(spinString[index]!='L')
    {
        std::cerr << "Invalid syntax: spin code string must start with 'L'" << std::endl;
        exit(1);
    }
    index++;
    if(spinString[index]!='0'&&
        spinString[index]!='1'&&
        spinString[index]!='2'&&
        spinString[index]!='3'&&
        spinString[index]!='4')
    {
        std::cerr << "Invalid syntax: second index of code string must be a number 0-4" << std::endl;
        exit(1);
    }
    else
        resultSpin.level=spinString[index] - '0'; //ascii math
    index++;
    if(spinString[index]!=':')
    {
        std::cerr << "Invalid syntax: missing colon seperator" << std::endl;
        exit(1);
    }
    index++;
    //flying modifier (optional)
    if(spinString[index]=='F')
    {
        resultSpin.isFlying = true;
        index++;
    }

    //first segment
    size_t segmentEnd;
    if(spinString.substr(index,3)=="cc[")
    {
        segmentEnd = spinString.find("]",index+3);
        if(segmentEnd==std::string::npos)
            std::cerr << "Invalid syntax: spin segment has unclosed brace" << std::endl;
        resultSpin.spinSegments.push_back(SpinSegment::toSpinSegmentFromCode(spinString.substr(index,segmentEnd-index+1)));
        index=segmentEnd+1;
    }
    else if(spinString.substr(index,2)=="c[")
    {
        segmentEnd = spinString.find("]",index+2);
        if(segmentEnd==std::string::npos)
            std::cerr << "Invalid syntax: spin segment has unclosed brace" << std::endl;
        resultSpin.spinSegments.push_back(SpinSegment::toSpinSegmentFromCode(spinString.substr(index,segmentEnd-index+1)));
        index=segmentEnd+1;
    }
    else
    {
        std::cerr << "Invalid syntax: invalid spin segment syntax (see examples)" << std::endl;
        exit(1);
    }

    bool hasSecondSegment = false;
    //transition
    if(spinString.substr(index,3)=="-j-")
    {
        resultSpin.features.changeFootByJump = true;
        index+=3;
        hasSecondSegment = true;
    }
    else if(spinString[index]=='+')
    {
        index++;
        hasSecondSegment = true;
    }

    if(hasSecondSegment)
    {
        //second segment
        if(spinString.substr(index,3)=="cc[")
        {
            segmentEnd = spinString.find("]",index+3);
            if(segmentEnd==std::string::npos)
                std::cerr << "Invalid syntax: spin segment has unclosed brace" << std::endl;
            resultSpin.spinSegments.push_back(SpinSegment::toSpinSegmentFromCode(spinString.substr(index,segmentEnd-index+1)));
            resultSpin.isChangeFoot = true;
            index=segmentEnd+1;
            if(resultSpin.spinSegments.at(0).direction!='r')
                resultSpin.changeDirectionFlag = true;
        }
        else if(spinString.substr(index,2)=="c[")
        {
            segmentEnd = spinString.find("]",index+2);
            if(segmentEnd==std::string::npos)
                std::cerr << "Invalid syntax: spin segment has unclosed brace" << std::endl;
            resultSpin.spinSegments.push_back(SpinSegment::toSpinSegmentFromCode(spinString.substr(index,segmentEnd-index+1)));
            resultSpin.isChangeFoot = true;
            index=segmentEnd+1;
            if(resultSpin.spinSegments.at(0).direction!='l')
                resultSpin.changeDirectionFlag = true;
        }
        else
        {
            std::cerr << "Invalid syntax: invalid spin segment syntax (see examples)" << std::endl;
            exit(1);
        }
    }

    //identify spin type
    resultSpin.baseType = identifySpinType(resultSpin);

    //final modifiers
    while(index<spinString.size()) //using while loop so that user can place the final modifiers in any order
    {
        if(spinString.substr(index,2)=="DE")
        {
            resultSpin.features.difficultEntrance = true;
            index+=2;
        }
        else if(spinString.substr(index,2)=="DX")
        {
            resultSpin.features.difficultExit = true;
            index+=2;
        }
        //adult specific features
        else if(spinString.substr(index,5)=="CBP2F") //all basic positions on second foot
        {
            resultSpin.spinSegments.at(1).features.allThreeBasicPositionsOnSecondFoot = true;
            index+=5;
        }
        else if(spinString.substr(index,3)=="CBP") //mutally exclusive with CBP2F
        {
            if(resultSpin.baseType=='k')
            {
                resultSpin.features.allThreeBasicPositionsAnywhere = true;
            }
            else
            {
                resultSpin.features.cleanChangeFootSpin = true;
            }
            index+=3;
        }
        else
        {
            std::cerr << "Invalid syntax: unknown spin modifier" << std::endl;
            exit(1);
        }
    }
    return resultSpin;
}
char Spin::identifySpinType(Spin& testSpin) //Note: unable to identify 2ft based on object structure alone since 2ft is a special case that is predefined. It must already be defined in the baseType (at which point this function is pointless)
{
    bool spinInOnePosition = false;
    if(testSpin.spinSegments.size()==0)
        return '\0';
    if(testSpin.spinSegments.size()==2) //logic for change foot spins
    {
        if(testSpin.spinSegments.at(0).spinPositions.size()==1&&testSpin.spinSegments.at(1).spinPositions.size()==1) //change foot spin
        {
            spinInOnePosition = true;
        }
    }
    else
    {
        if(testSpin.spinSegments.at(0).spinPositions.size()==1)
        {
            spinInOnePosition = true;
        }
    }
    if(spinInOnePosition)
    {
        switch(testSpin.spinSegments.at(0).spinPositions.at(0).position)
        {
            //2ft spin is a special case handled by different function
            case 'c':
                return 'c';
                break;
            case 's':
                return 's';
                break;
            case 'u':
                return 'u';
                break;
            case 'l':
                return 'l';
                break;
            default:
                throw;
        }
    }
    else //must be a combo spin
    {
        return 'k';
    }
}
