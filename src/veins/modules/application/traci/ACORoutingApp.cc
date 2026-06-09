#include "ACORoutingApp.h"
Define_Module(ACORoutingApp);
Register_Class(ACORoutingApp);

void ACORoutingApp::initialize(int stage) {
    DemoBaseApplLayer::initialize(stage);

    if (stage == 0) {
        myId = getParentModule()->getIndex();  // خذ معرف العقدة

        evaporationRate = 0.1;
        explorationFactor = 0.3;

        EV << "ACO Routing App initialized on node " << myId << endl;

        // جدولة حدث التبخر كل 5 ثواني
        cMessage* evaporateMsg = new cMessage("evaporate");
        scheduleAt(simTime() + 5.0, evaporateMsg);
    }
}

void ACORoutingApp::onBSM(DemoSafetyMessage* bsm) {
    // هادي الدالة بتنادى كل مرة نوصل فيها رسالة
    // نحصل على معلومات المرسل من الرسالة مباشرة
    int senderId = (int)bsm->getSenderPos().x;  // استخدام الموقع كمعرف مؤقت

    // تحديث الفيرمون
    updatePheromone(senderId, myId, 1.0);

    EV << "Node " << myId << " received BSM from node " << senderId << endl;
}

void ACORoutingApp::handleSelfMsg(cMessage* msg) {
    if (strcmp(msg->getName(), "evaporate") == 0) {
        evaporatePheromones();
        scheduleAt(simTime() + 5.0, msg);
    }
    else if (strcmp(msg->getName(), "sendData") == 0) {
        // حان وقت إرسال بيانات
        sendMessage("Hello from ACO routing!");
        scheduleAt(simTime() + 10.0, msg);  // أرسل كل 10 ثواني
    }
    else {
        DemoBaseApplLayer::handleSelfMsg(msg);
    }
}

void ACORoutingApp::updatePheromone(int destination, int neighbor, double quality) {
    pheromoneTable[destination][neighbor].value += quality;
    pheromoneTable[destination][neighbor].timestamp = simTime();

    if (pheromoneTable[destination][neighbor].value > 10.0) {
        pheromoneTable[destination][neighbor].value = 10.0;
    }
}

int ACORoutingApp::selectNextHop(int destination) {
    if (pheromoneTable.find(destination) == pheromoneTable.end()) {
        return -1;  // اختر عشوائي
    }

    double randVal = uniform(0, 1);
    if (randVal < explorationFactor) {
        EV << "Exploring random path!" << endl;
        return -1;
    }

    int bestNeighbor = -1;
    double maxPheromone = -1;

    for (auto& neighbor : pheromoneTable[destination]) {
        if (neighbor.second.value > maxPheromone) {
            maxPheromone = neighbor.second.value;
            bestNeighbor = neighbor.first;
        }
    }

    return bestNeighbor;
}

void ACORoutingApp::evaporatePheromones() {
    int evaporatedCount = 0;

    for (auto& destEntry : pheromoneTable) {
        for (auto& neighborEntry : destEntry.second) {
            neighborEntry.second.value *= (1 - evaporationRate);

            if (neighborEntry.second.value < 0.01) {
                neighborEntry.second.value = 0;
                evaporatedCount++;
            }
        }
    }

    EV << "Evaporated " << evaporatedCount << " pheromone entries" << endl;
}

void ACORoutingApp::sendMessage(const char* data) {
    DemoSafetyMessage* bsm = new DemoSafetyMessage();

    bsm->setSenderPos(mobility->getPositionAt(simTime()));
    //bsm->setDemoData(strlen(data));

    // حدد الـ next hop
    int nextHop = selectNextHop(0);  // 0 = destination للاختبار

    EV << "Node " << myId << " sending message via next hop: " << nextHop << endl;

    sendDown(bsm);
}
