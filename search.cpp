/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>
#include <cstdlib>

const int EXPLORE_CHUNK_DRIVES = 16;
const int SWITCH_MARGIN = 2;

Search::Search(Mothership &mothership)
    : mothership(mothership),
      robotCount(mothership.getRobotCount()),
      limit(robotCount, TETHER_LENGTH),
      latest(robotCount),
      alive(robotCount, 1)
{
  seafloorSurvey.setRobotCount(robotCount);
  for(const Location &a : mothership.getAbysses())
    limit[a.robot] = std::min(limit[a.robot], a.segment - 1);
}

void Search::refresh(int robot, int position)
{
  Entry &e = latest[robot];
  ++e.version;
  e.robot = robot;
  e.position = position;
  if(position >= limit[robot])
  {
    alive[robot] = 0;
    return;
  }
  e.signal = seafloorSurvey.getSignalStrength({robot, position});
  heap.push(e);
}

bool Search::topIsValid()
{
  while(!heap.empty())
  {
    const Entry &t = heap.top();
    if(alive[t.robot] && t.version == latest[t.robot].version)
      return true;
    heap.pop();
  }
  return false;
}

void Search::rebuildHeap(int activeRobot)
{
  std::vector<Entry> live;
  live.reserve(robotCount);
  for(int r =0; r<robotCount; ++r)
  {
    if(alive[r] && r!=activeRobot)
      live.push_back(latest[r]);
  }
  heap = std::priority_queue<Entry, std::vector<Entry>, EntryLess>(EntryLess(), std::move(live));
}

SearchResult Search::findShipwreck()
{
  for (int r = 0; r < robotCount; ++r)
  {
    latest[r].version = 0;
    refresh(r, mothership.getRobotPosition(r));
  }

  int active = mothership.getActiveRobot();
  ++latest[active].version;
  int activePos = mothership.getRobotPosition(active);
  int chunkLeft = 0;

  while(true)
  {
    const bool haveActive = alive[active] != 0;
    const bool haveOther = topIsValid();
    if(!haveActive &&!haveOther)
      break;

    bool stay = false;
    if(haveActive)
    {
      if(!haveOther)
        stay = true;
      else
      {
        const Entry &best = heap.top();
        const Entry me = {seafloorSurvey.getSignalStrength({active, activePos}), activePos, active, 0};
        if(EntryLess()(best, me))
          stay = true;
        else if(me.signal>0)
          stay = best.signal < me.signal + SWITCH_MARGIN;
        else
          stay = best.signal == 0 && chunkLeft >0;
      }
    }

    if(!stay)
    {
      const Entry target = heap.top();
      heap.pop();
      ++latest[target.robot].version;
      if(haveActive)
        refresh(active, activePos);
      mothership.switchToRobot(target.robot);
      active = target.robot;
      activePos = target.position;
      chunkLeft = EXPLORE_CHUNK_DRIVES;
    }

    const DriveResult result = mothership.driveActiveRobot(std::min(MAX_SEGMENTS_PER_DRIVE, limit[active]-activePos));
    activePos = mothership.getRobotPosition(active);

    if(result.reason == DriveStopReason::ShipwreckFound)
      return SearchResult{true, Location{active, activePos}};

    --chunkLeft;
    if(result.reason == DriveStopReason::DebrisFound)
    {
      seafloorSurvey.recordDebris({active, activePos});
      const int left = (active+robotCount-1) % robotCount;
      const int right = (active+1) % robotCount;
      if(left!=active && alive[left])
      {
        const int p = mothership.getRobotPosition(left);
        if(std::abs(p-activePos) <= SIGNAL_RANGE)
          refresh(left,p);
      }
      if(right!=active && right != left && alive[right])
      {
        const int p = mothership.getRobotPosition(right);
        if(std::abs(p-activePos) <= SIGNAL_RANGE)
          refresh(right,p);
      }
    }
    if(activePos>= limit[active])
      alive[active] = 0;

    if(heap.size()>static_cast<size_t>(robotCount+robotCount/4 + 1024))
      rebuildHeap(active);
  }
  
  return SearchResult{false, Location{}};
}
