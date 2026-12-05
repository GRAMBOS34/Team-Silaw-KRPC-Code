#include "checkpoint_read.h"

std::vector<int> cpr::getCheckpointIDs(std::string &payload){
    std::vector<int> checkpointIDs;

    // Using regex, we extract the values we need in an interable form
    const std::regex id_regex("\\\"checkpoint_id\\\"\\s*:\\s*(-?[0-9]+)"); 
    std::sregex_iterator it(payload.begin(), payload.end(), id_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        const std::smatch& m = *it;
        checkpointIDs.push_back(std::stoi(m[1]));
    }

    return checkpointIDs;
}

cpr::positionList cpr::getPositions(std::string &payload){
    positionList targetPositions;

    const std::regex position_regex("\\\"position\\\"\\s*:\\s*\\[\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)");
    std::sregex_iterator it(payload.begin(), payload.end(), position_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        cpr::position currentTargetPos;

        currentTargetPos.x = std::stod((*it)[1]);
        currentTargetPos.y = std::stod((*it)[2]);
        currentTargetPos.z = std::stod((*it)[3]);

        targetPositions.push_back(currentTargetPos);
    }

    return targetPositions;
}

cpr::quaternionList cpr::getQuaternions(std::string &payload){
    quaternionList quaternions;

    const std::regex position_regex("\\\"quaternion\\\"\\s*:\\s*\\[\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*,\\s*(-?[0-9.eE+]+)\\s*");
    std::sregex_iterator it(payload.begin(), payload.end(), position_regex);
    std::sregex_iterator end;

    for (; it != end; ++it){
        cpr::quaternion currentTargetQuat;

        currentTargetQuat.w = std::stod((*it)[1]);
        currentTargetQuat.x = std::stod((*it)[2]);
        currentTargetQuat.y = std::stod((*it)[3]);
        currentTargetQuat.z = std::stod((*it)[4]);

        quaternions.push_back(currentTargetQuat);
    }

    return quaternions;
}

std::map<int, cpr::pose> cpr::checkpointPositions(
    std::vector<int> &vectorIDs, 
    positionList &positions, 
    quaternionList &quaternions
){
    std::map <int, cpr::pose> poses;

    for (int i = 0; i < vectorIDs.size(); i++){
        int positionIdx = i * 2; // because each list has 2 elements per item in each list
        int quaternionIdx = positionIdx + 1; // skips over to odd numbers since we want the one in the "attitude"

        cpr::pose currentPose;
        currentPose.coords = positions[positionIdx];
        currentPose.orientation = quaternions[quaternionIdx];

        poses[vectorIDs[i]] = currentPose;
    }

    return poses;
}

std::map<int, cpr::pose> cpr::markerPositions(
    std::vector<int> &vectorIDs, 
    positionList &positions, 
    quaternionList &quaternions
){
    std::map <int, cpr::pose> poses;

    for (int i = 0; i < vectorIDs.size(); i++){
        int quaternionIdx = i * 2; // gets the quats in even indices since those are inside "marker_pose"
        int positionIdx = quaternionIdx + 1; // skip over to odd indices since we want the one in "marker_pose"

        cpr::pose currentPose;
        currentPose.coords = positions[positionIdx];
        currentPose.orientation = quaternions[quaternionIdx];

        poses[vectorIDs[i]] = currentPose;
    }

    return poses;
}