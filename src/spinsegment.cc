#include "spinsegment.hh"

SpinSegment::SpinSegment(bool direction, char footness)
{
    this->footness = footness;
    if(direction)
        this->direction = 'l';
    else
        this->direction = 'r';
}
void SpinSegment::swapDirection()
{
    if(direction=='r')
        direction='l';
    else if(direction=='l')
        direction='r';
}
void SpinSegment::swapFootness()
{
    if(footness=='b')
        footness='f';
    else if(footness=='f')
        footness='b';
}
std::vector<char> SpinSegment::getUsedPositions() const
{
    std::vector<char> usedPositions;
    for(size_t i=0;i<spinPositions.size();i++)
    {
        usedPositions.push_back(spinPositions.at(i).position);
    }
    return usedPositions;
}
int SpinSegment::getBulletCount() const
{
    int sumOfBullets = 0;

    //count features and variations on all spin positions
    for(size_t i=0;i<spinPositions.size();i++)
    {
        sumOfBullets += spinPositions.at(i).variations.size();
        sumOfBullets += spinPositions.at(i).features.size();
    }

    //count segement specific features
    if(features.difficultChangeOfPosition)
        sumOfBullets++;
    if(features.allThreeBasicPositionsOnSecondFoot)
        sumOfBullets++;

    return sumOfBullets;
}
int SpinSegment::getVariationCount() const
{
    int sumOfVariations = 0;

    //count variations on all spin positions
    for(size_t i=0;i<spinPositions.size();i++)
    {
        sumOfVariations += spinPositions.at(i).variations.size();
    }

    return sumOfVariations;
}
bool SpinSegment::hasDifficultChangeOfPosition() const
{
    for(size_t i=1;i<this->spinPositions.size();i++)
    {
        char previousPosition = this->spinPositions.at(i-1).position;
        char currentPosition = this->spinPositions.at(i).position;
        if(previousPosition=='s'||previousPosition=='u'||previousPosition=='l')
        {
            if(currentPosition=='c')
            {
                return true;
            }
        }
    }
    return false;
}
bool SpinSegment::hasAllPrimaryPositions() const
{
    bool hasCamel = false;
    bool hasSit = false;
    bool hasUpright = false;
    bool hasLayback = false;
    for(size_t j=0;j<this->spinPositions.size();j++)
    {
        if(this->spinPositions.at(j).position=='c')
            hasCamel = true;
        else if(this->spinPositions.at(j).position=='s')
            hasSit = true;
        else if(this->spinPositions.at(j).position=='u')
            hasUpright = true;
        else if(this->spinPositions.at(j).position=='l')
            hasLayback = true;
    }
    if(hasCamel && hasSit && (hasUpright||hasLayback))
        return true;
    return false;
}
std::string SpinSegment::getDirectionString() const
{
    if(direction=='r')
        return "ccw";
    else if(direction=='l')
        return "cw";
    return "";
}
std::string SpinSegment::getFootnessString() const
{
    if(footness=='b')
        return "back";
    else if(footness=='f')
        return "forward";
    return "";
}
std::string SpinSegment::toCode() const
{
    std::string resultString = "";

    //direction
    if(this->direction=='r')
        resultString += "cc[";
    else if(this->direction=='l')
        resultString += "c[";

    //footness
    if(this->footness=='b')
        resultString += "Bw";
    else if(this->footness=='f')
        resultString += "Fw";

    for(size_t i=0;i<spinPositions.size();i++)
    {
        resultString += spinPositions.at(i).toCode();
        if(i!=spinPositions.size()-1)
            resultString += "+";
    }
    resultString += "]";

    return resultString;
}
std::string SpinSegment::prettyPrint() const
{
    std::string resultString = "";

    //direction
    if(this->direction=='r')
        resultString += "(ccw)[ ";
    else if(this->direction=='l')
        resultString += "(cw)[ ";

    //footness
    if(this->footness=='b')
        resultString += "back ";
    else if(this->footness=='f')
        resultString += "forward ";

    for(size_t i=0;i<spinPositions.size();i++)
    {
        resultString += spinPositions.at(i).prettyPrint();
        if(i!=spinPositions.size()-1)
            resultString += " + ";
    }
    resultString += " ]";

    return resultString;
}
SpinSegment SpinSegment::toSpinSegmentFromCode(std::string segmentString)
{
    size_t index = 0;
    bool direction;
    char footness;
    if(segmentString.substr(index,3)=="cc[")
    {
        direction = false;
        index+=3;
    }
    else if(segmentString.substr(index,2)=="c[")
    {
        direction = true;
        index+=2;
    }
    //Note: due to the calling function needing to reliably find the beginning and the end of the segment string it is not necessary to check that the opening token and closing tokens are valid as they should always be valid.

    if(segmentString.substr(index,2)=="Fw")
    {
        footness = 'f';
        index+=2;
    }
    else if(segmentString.substr(index,2)=="Bw")
    {
        footness = 'b';
        index+=2;
    }
    else
    {
        std::cerr << "Invalid syntax: first position must be prefixed with Fw for forward-spin or Bw for back-spin." << std::endl;
        exit(1);
    }
    SpinSegment resultSegment = SpinSegment(direction,footness);

    //Positions
    int positionEnd;
    while(segmentString.find("+",index)!=std::string::npos)
    {
        positionEnd = segmentString.find("+",index);
        resultSegment.spinPositions.push_back(SpinPosition::toSpinPositionFromCode(segmentString.substr(index,positionEnd-index),&resultSegment));
        index=positionEnd+1;
    }
    //last position
    positionEnd = segmentString.find("]",index); //Note: due to the calling function needing to reliably find the beginning and the end of the segment string it is not necessary to check that the opening token and closing tokens are valid as they should always be valid.
    resultSegment.spinPositions.push_back(SpinPosition::toSpinPositionFromCode(segmentString.substr(index,positionEnd-index),&resultSegment));

    //Difficult change of position feature
    resultSegment.features.difficultChangeOfPosition = hasDifficultChangeOfPosition(resultSegment);

    return resultSegment;
}
bool SpinSegment::hasDifficultChangeOfPosition(SpinSegment& testSegment)
{
    for(size_t i=1;i<testSegment.spinPositions.size();i++)
    {
        char previousPosition = testSegment.spinPositions.at(i-1).position;
        char currentPosition = testSegment.spinPositions.at(i).position;
        if(previousPosition=='s'||previousPosition=='u'||previousPosition=='l')
        {
            if(currentPosition=='c')
            {
                return true;
            }
        }
    }
    return false;
}
