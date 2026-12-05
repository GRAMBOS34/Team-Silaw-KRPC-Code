#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

#include <regex>
#include <vector>
#include <map>

struct position { double x, y, z; };
struct quaternion { double w, x, y, z; };
struct pose {
    position coords;
    quaternion orientation;
};

using positionList = std::vector<position>;
using quaternionList = std::vector<quaternion>;

// CPR = Checkpoint Read
namespace CPR{
    std::vector<int> getCheckpointIDs(std::string &payload);
    positionList getPositions(std::string &payload);
    quaternionList getQuaternions(std::string &payload);
    std::map<int, pose> checkpointPositions(
        std::vector<int> &vectorIDs, 
        positionList &positions, 
        quaternionList &quaternions);

    std::map<int, pose> markerPositions(
        std::vector<int> &vectorIDs, 
        positionList &positions, 
        quaternionList &quaternions);
}