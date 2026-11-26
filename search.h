/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <queue>
#include <vector>
#include "mothership.h"
#include "seafloor_survey.h"

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  struct Entry
  {
    int signal;
    int position;
    int robot;
    unsigned version;
  };
  struct EntryLess
  {
    bool operator()(const Entry &a, const Entry &b) const
    {
      if(a.signal != b.signal) return a.signal < b.signal;
      if(a.position != b.position) return a. position > b.position;
      return a.robot > b.robot;
    }
  };
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL

  int robotCount;
  std::vector<int> limit;
  std::vector<Entry> latest;
  std::vector<char> alive;
  std::priority_queue<Entry, std::vector<Entry>, EntryLess> heap;

  void refresh(int robot, int position);
  bool topIsValid();
  void rebuildHeap(int activeRobot);
};
