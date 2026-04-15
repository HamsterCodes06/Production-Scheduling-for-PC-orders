#ifndef CONSTANT_H_
#define CONSTANT_H_

const int NUMBER_COMP            = 10;

const int NUMBER_PC_MODELS       = 16;

const int NUMBER_COMP_PER_MODEL  = 4;

const int RUNNING_COST_PER_CYCLE = 100;

const int AVAIL_PROD_CYCLES      = 10000;

const int ORDER_BUNDLE_QUANT_MIN = 120;

const int ORDER_BUNDLE_QUANT_MAX = 200;

const int ORDER_QUANT_MIN        = 1;

const int ORDER_QUANT_MAX        = 30;

const int UNIT_PROFIT_RATE_MIN   = 45;

const int UNIT_PROFIT_RATE_MAX   = 75;

const int ORDER_CANCEL_PENALTY   = 3;

const int DISCOUNT_PER_500_UNITS = 18;


const string CompId_nameMap[NUMBER_COMP] = {"Pintel CPU 3GHz", 
                                            "Pintel CPU 5GHz", 
                                            "IMD CPU 3GHz", 
                                            "IMD CPU 5GHz",
                                            "Pintel motherboard", 
                                            "IMD motherboard", 
                                            "Memory 16GB",
                                            "Memory 32GB", 
                                            "Hard disk 1TB", 
                                            "Hard disk 2TB"};

const int CompIdCost[NUMBER_COMP] = {1000, 1500, 1000, 1500, 250, 250, 100, 200, 300, 400};

const int PCIdReqComp[NUMBER_PC_MODELS][NUMBER_COMP_PER_MODEL] = { {0, 4, 6, 8},
                                                                   {0, 4, 6, 9},
                                                                   {0, 4, 7, 8},
                                                                   {0, 4, 7, 9},
                                                                   {1, 4, 6, 8},
                                                                   {1, 4, 6, 9},
                                                                   {1, 4, 7, 8},
                                                                   {1, 4, 7, 9},
                                                                   {2, 5, 6, 8},
                                                                   {2, 5, 6, 9},
                                                                   {2, 5, 7, 8},
                                                                   {2, 5, 7, 9},
                                                                   {3, 5, 6, 8},
                                                                   {3, 5, 6, 9},
                                                                   {3, 5, 7, 8},
                                                                   {3, 5, 7, 9} };

const int PCIdReqCyc[NUMBER_PC_MODELS] = { 4, 5, 5, 6, 5, 6, 6, 7, 4, 5, 5, 6, 5, 6, 6, 7 };


class Unit{
protected:
    int id;
    int cost;

public:
    Unit(int i, int c) {
        id = i;
        cost = c;
    }

    int getId() {
        return id;
    }

    int getCost() const {
        return cost;
    }

};


class Component: public Unit{
public:
    Component(int compId) : Unit(compId, CompIdCost[compId]){}
};

class Product: public Unit{
private:
    int cycles;

public:
    Product(int);
    int getCycles() const;
    int getRequiredComp(int) const;
    int PcCost(int);

};


class Order {
private:
    int orderId;
    int PCid;
    int quantity;
    int unitProfit;
    int pcCost;

public:
    Order(int id, int pcId, int qty, int profit) {
        orderId = id;
        PCid = pcId;
        quantity = qty;
        unitProfit = profit;

        Product product(PCid);
        pcCost = product.getCost();
    }

    int UnitProfit() const;
    int UnitPCPrice() const;
    int TotalProfit() const;
    int UnitProfitAfterDiscount();
    int TotalProfitAfterDiscount();

    bool operator<(Order o) const;

    int getOrderId() const {
        return orderId;
    }

    int getPCid() const {
        return PCid;
    }

    int getQuantity() const {
        return quantity;
    }

    // int getPenaltyAmount() const {
    //     return UnitPCPrice() * quantity * (ORDER_CANCEL_PENALTY / 100.0);
    // }


};


class Schedule {
private:
    vector<Order> allOrders;
    vector<Order> satisfiedOrders;
    vector<Order> cancelledOrders;
    vector<int> noOfEachPcProduced;
    vector<int> noOfEachComponentReq;
    int totalCyclesUsed;
    int totalProfit;

public:
    Schedule();
    void OrderInput();
    void ScheduleReport();

};


Product::Product(int pcId) : Unit(pcId, 0){
    cycles = PCIdReqCyc[pcId];
    cost = PcCost(pcId);
}

int Product::PcCost(int pcId) {
    int totalCost = 0;
    for (int i = 0; i < NUMBER_COMP_PER_MODEL; i++)
    {
        int compId = PCIdReqComp[pcId][i];

        totalCost += CompIdCost[compId];
    }

    int pcCycles = PCIdReqCyc[pcId];

    totalCost += pcCycles * RUNNING_COST_PER_CYCLE;
    
    return totalCost;
    
}


int Product::getCycles() const {
    return cycles;
}


int Product::getRequiredComp(int i) const {
    if (i >= 0 && i < NUMBER_COMP_PER_MODEL)
    {
        return PCIdReqComp[id][i];
    }
    
    else {
        return -1;
    }
}


int Order::UnitProfit() const {
    return pcCost * (unitProfit / 100.0);

}

int Order::UnitPCPrice() const {
    return pcCost + UnitProfit();
}

int Order::TotalProfit() const {
    return quantity * UnitProfit();
}

int Order::UnitProfitAfterDiscount() {
    
}

int Order::TotalProfitAfterDiscount() {

}

bool Order::operator<(Order o) const {
    return unitProfit > o.unitProfit;
}

Schedule::Schedule() {
    noOfEachPcProduced.assign(NUMBER_PC_MODELS, 0);
    noOfEachComponentReq.assign(NUMBER_COMP, 0);
}

void Schedule::OrderInput() {
    ifstream fin;
    fin.open("OrderBundle.txt");

    string line;

    cout << "orderId" << setw(15) << "PCId" << setw(20) 
    << "orderQuantity" << setw(20) << "unitProfitRate" << endl; 

    while (getline(fin, line))
    {
        string sub = line.substr(1, line.length() - 2);
    
        for (int i = 0; i < sub.length(); i++)
        {
            if (sub[i] == ',')
            {
                sub[i] = ' ';
            }

        }

        // logic to split the array read from the file into four parts taken from;
        // https://cplusplus.com/reference/sstream/stringstream/stringstream/

        stringstream ss;
        int orderId;
        int PCId; 
        int orderQuantity; 
        int unitProfitRate;

        ss << sub;

        ss >> orderId >> PCId >> orderQuantity >> unitProfitRate;

        cout << orderId << setw(20) << PCId << setw(20) 
        << orderQuantity << setw(20) << unitProfitRate << endl;

        Order order(orderId, PCId, orderQuantity, unitProfitRate);
        allOrders.push_back(order);

    }

    fin.close( );

}

void Schedule::ScheduleReport() {
    ofstream outFile;
	outFile.open("dataOut.txt");

    for (int i = 0; i < allOrders.size(); i++)
    {
        int pcId = allOrders[i].getPCid();
        int quantity = allOrders[i].getQuantity();

        int noOfCyclesNeeded = PCIdReqCyc[pcId] * quantity;

        if (totalCyclesUsed + noOfCyclesNeeded <= AVAIL_PROD_CYCLES)
        {
            satisfiedOrders.push_back(allOrders[i]);
            totalCyclesUsed += noOfCyclesNeeded;
            totalProfit += allOrders[i].TotalProfit();

            noOfEachPcProduced[pcId] += quantity;

            for (int j = 0; j < NUMBER_COMP_PER_MODEL; j++)
            {
                int compId = PCIdReqComp[pcId][j];
                noOfEachComponentReq[compId] += quantity;
            }
            
        }

        else {
            cancelledOrders.push_back(allOrders[i]);
            // totalProfit -= allOrders[i].getPenaltyAmount();
        }
        
    }

    outFile << "List of orders received: " << endl;
    for (int i = 0; i < allOrders.size(); i++)
    {
        int pcId = allOrders[i].getPCid();
        int quantity = allOrders[i].getQuantity();

        outFile << "Order ID: " << allOrders[i].getOrderId() << endl << setw(20)
        << "PC ID: " << allOrders[i].getPCid() << endl << "Required Componenets: "
        << endl << setw(20);

        for (int j = 0; j < NUMBER_COMP_PER_MODEL; j++)
        {
            int compId = PCIdReqComp[pcId][j];
            outFile << CompId_nameMap[compId] << "  " << "(cost = $" << CompIdCost[compId] << ".00)" << endl << setw(40);

        }

        int runningCostPerUnit = PCIdReqCyc[pcId] * RUNNING_COST_PER_CYCLE;
        outFile << setw(15) << "Running cost per unit = $" << runningCostPerUnit << endl;
        outFile << setw(10) << "Order value = $" << allOrders[i].UnitPCPrice() * quantity << endl;
        outFile << setw(10) << "Order profut = $" << allOrders[i].TotalProfit() << endl;
        
    }
    
    outFile << "Total orders for the whole bundle: " << allOrders.size() << endl;
    
    outFile << "Proposed schedule: " << endl;
    for (int i = 0; i < satisfiedOrders.size(); i++)
    {
        outFile << setw(10) << "[" << satisfiedOrders[i].getOrderId() << ", "
        << satisfiedOrders[i].getPCid() << ", " << satisfiedOrders[i].getQuantity() << ", ";
    }

    outFile << "Total orders in the schedule: " << satisfiedOrders.size() << endl;
    outFile << "Total cycles to be used in the schedule: " << totalCyclesUsed << endl;

    outFile << "PCs to be produced in the schedule: " << endl;

    for (int i = 0; i < NUMBER_PC_MODELS; i++)
    {
        if (noOfEachPcProduced[i] > 0)
        {
            outFile << setw(10) << "PC ID = " << i << ": " <<  noOfEachPcProduced[i] << endl;
        }
        
    }

    outFile << endl;

    outFile << "Components needed for the schedule:" << endl;

    for (int i = 0; i < NUMBER_COMP; i++)
    {
        if (noOfEachComponentReq[i] > 0)
        {
            outFile << setw(10) << CompId_nameMap[i] << ": " << noOfEachComponentReq[i] << endl;
        }
        
    }

    outFile << endl << endl;
    
    outFile << "Orders to be cancelled based on the schedule:" << endl;

    for (int i = 0; i < cancelledOrders.size(); i++)
    {
        outFile << "[" << cancelledOrders[i].getOrderId() << ", " 
        << cancelledOrders[i].getPCid() << ", " << cancelledOrders[i].getQuantity() << ", ";
    }
    
    outFile << "Total cancelled orders: " << cancelledOrders.size() << endl;
    
    // double totalCancelPenalty;

    // for (int i = 0; i < cancelledOrders.size(); i++)
    // {
    //     totalCancelPenalty += cancelledOrders[i].getPenaltyAmount();
    // }

    //outFile << "Total cancelled orders cost: " << totalCancelPenalty << endl;
    
    outFile << "---------------------------------------------------" << endl
    << "---------------------------------------------------" << endl
    << "---------------------------------------------------" << endl;

    outFile << setw(10) << "Total profit (without CPU discount): $" << totalProfit << endl;
    outFile << setw(10) << "Total profit (with CPU discount): $" << totalProfit << endl;

    outFile << "---------------------------------------------------" << endl
    << "---------------------------------------------------" << endl
    << "---------------------------------------------------" << endl;

    outFile.close();
};


#endif /* CONSTANT_H_ */
