/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"
#include <algorithm>

void SeafloorSurvey::setRobotCount(int count)
{
  robotCount = count;
  debrisByRobot.assign(count, {});
}

void SeafloorSurvey::recordDebris(Location location)
{
  std::vector<int> &v = debrisByRobot[location.robot];
  if(v.empty() || v.back() < location.segment)
    v.push_back(location.segment);
}

int SeafloorSurvey::countInRange(int robot, int lo, int hi) const
{
  const std::vector<int> &v = debrisByRobot[robot];
  return static_cast<int>(std::upper_bound(v.begin(), v.end(), hi) - 
                          std::lower_bound(v.begin(), v.end(), lo));
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  const int lo = location.segment - SIGNAL_RANGE;
  const int hi = location.segment + SIGNAL_RANGE;
  const int r = location.robot;
  int total = countInRange(r, lo, hi);
  const int left = (r+robotCount-1) % robotCount;
  const int right = (r+1) % robotCount;
  if(left != r)
  {
    total += countInRange(left, lo, hi);
  }
  if(right != r && right != left)
  {
    total += countInRange(right, lo, hi);
  }
  return total;
}

/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/