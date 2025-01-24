#include <algorithm>
#include <cmath>
#include <ctime>
#include <fstream>
#include <iostream>
#include <ostream>
#include <random>
#include <sstream>
#include <vector>
using namespace std;


const double ELASTICITY=-1.545;
//assume every person spends 232 dollars;
const double PRICE_PER_PERSON=232;
double optimize(int nTourists) {
    //assuming maximum of 20,000
    double percentIncrease = (nTourists-20000.00)/20000.00;
    //price percent decrease is the elasticity 
    double pricePercentIncrease=(percentIncrease)/ELASTICITY;
    double absolutePriceIncrease=pricePercentIncrease*PRICE_PER_PERSON;
    return absolutePriceIncrease;
}

int main() {
cout << optimize(10000);
//Main Loop until 30,000 tourists
// for (int i=0;i<30000;i++) {


// }



}

