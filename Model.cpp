#include <algorithm>
#include <cmath>
#include <ctime>
#include <fstream>
#include <iostream>
#include <ostream>
#include <random>
#include <sstream>
#include <vector>
#include <fstream>
using namespace std;


const double ELASTICITY=-1.545;
//assume every person spends 232 dollars, 400 to live there;
const double PRICE_PER_PERSON=232.00+400.00;
const double AVG_TOURISTS=4383.00;
double optimize(int nTourists) {
    //assuming normal of 20,000
    double percentIncrease = (nTourists-AVG_TOURISTS)/AVG_TOURISTS;
    //price percent decrease is the elasticity 
    double pricePercentIncrease=(percentIncrease)/ELASTICITY;
    double absolutePriceIncrease=pricePercentIncrease*PRICE_PER_PERSON;
    return absolutePriceIncrease;
}

//KG
const double AIR_POLLUTION_PER_CAPITA=421.3;
//4.9 lbs  per person per day = 2.2226
const double WASTE_PER_CAPITA=2.2226;
const double WATER_USAGE_PER_CAPITA=400;
const double MAX_WASTE=74600;
//12445000 L is the max water usage
//30,000 is Juneau's population
const double MAX_WATER_USAGE=12445000;
const double JUNEAU_POP=30000;
const double CIV_WATER_PER_CAPITA=383.0;
//KG
//calculated using air pressure of Juneau to calculated total mass of air * 0.5% for co2 toxicity
const double MAX_AIR_POLLUTION=2.9134e11;
double wasteNorm(int nTourists) {
return (WASTE_PER_CAPITA*nTourists)/(MAX_WASTE);
}

double pollutionNorm(int nTourists) {
return (AIR_POLLUTION_PER_CAPITA*nTourists)/(MAX_AIR_POLLUTION);
}

double waterNorm(int nTourists) {
return (WATER_USAGE_PER_CAPITA*nTourists+(JUNEAU_POP*CIV_WATER_PER_CAPITA))/(MAX_WATER_USAGE);
}

/** 
 * This function calculates the satisfaction of the citizens
 * TO DO: Add equation
 */
double civSatisfaction(int nTourists) {
return max((-3.42e-6 * pow(nTourists,2)+ 0.0206* nTourists + 1.2992)*0.01,0.00);
}

double bestIndex=-10.0;
double bestTourists=0;
int main() {
fstream fout;
fout.open("newData.csv",ios::out);
fout << "Tourists, Environmental Index, Satisfaction Index, Water Pollution, Air Pollution, Waste, Dissatisfaction, Local Economic Benefits, Minimum Index, Revenue" << endl;
//Main Loop until 30,000 tourists
for (int i=0;i<=AVG_TOURISTS;i++) {
double profit = optimize(i);
double enviromentalIndex = 1 + ((-pollutionNorm(i)) + (-wasteNorm(i)) + (-waterNorm(i)))/3.0;
double satisfactionIndex = (i/AVG_TOURISTS) - civSatisfaction(i);
satisfactionIndex*=0.5;
satisfactionIndex+=0.5;
double minimumIndex = min(enviromentalIndex,satisfactionIndex);
if (minimumIndex>bestIndex) {
bestIndex=minimumIndex;
bestTourists=i;
}
fout << i  << "," << enviromentalIndex<< "," << satisfactionIndex<< "," << waterNorm(i) << "," << pollutionNorm(i)<< "," << wasteNorm(i)<< "," << civSatisfaction(i) << "," << i/AVG_TOURISTS << "," << minimumIndex << "," << (PRICE_PER_PERSON+optimize(i))*i << endl;
}
cout << "Tourists: " << bestTourists << " Percent increase: "  << optimize(bestTourists)/PRICE_PER_PERSON <<" Raise Prices: " << optimize(bestTourists) << " Revenue: " << (PRICE_PER_PERSON+optimize(bestTourists))*bestTourists << " Best Index: " << bestIndex<< endl;
fout.close();
}

