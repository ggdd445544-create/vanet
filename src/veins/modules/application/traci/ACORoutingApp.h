#ifndef ACOROUTINGAPP_H
#define ACOROUTINGAPP_H

#include <map>
using namespace std;

#include "veins/modules/application/ieee80211p/DemoBaseApplLayer.h"
#include "veins/modules/messages/DemoSafetyMessage_m.h"

using namespace veins;

class VEINS_API ACORoutingApp : public DemoBaseApplLayer {
public:
    void initialize(int stage) override;
    void onBSM(DemoSafetyMessage* bsm) override;  // هادي هي دالة الاستقبال الصح
    void handleSelfMsg(cMessage* msg) override;

protected:
    struct Pheromone {
        double value;
        simtime_t timestamp;
        int neighborId;
    };

    map<int, map<int, Pheromone>> pheromoneTable;

    double evaporationRate;
    double explorationFactor;

    void updatePheromone(int destination, int neighbor, double quality);
    int selectNextHop(int destination);
    void evaporatePheromones();
    void sendMessage(const char* data);

    int myId;  // معرف العقدة
};

#endif
