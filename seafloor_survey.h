/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE
  void setRobotCount(int count);

private:
  std::vector<std::vector<int>> debrisByRobot;

  // int discoveriesRecorded = 0; // EXAMPLE
  int countInRange(int robot, int lo, int hi) const;
  int robotCount = 0;
};
