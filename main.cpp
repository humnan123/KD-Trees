#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <map>
#include "Point2D.hpp"
#include "PointST.hpp"
#include "KdTreeST.hpp"
#include "stopwatch.hpp"

#include "RectHV.hpp"

using namespace std;

int main() {
    srand(time(0));
        fstream file("input100k.txt");
    if (!file) {
    cerr << "Error: could not open file\n";
    return 1;
}
    KdTreeST<int> kd;
    int i=1;
    double x, y;

    while(file>>x>>y){
        Point2D p(x,y);
        kd.put(p,i);
        i++;
    }
    Stopwatch t;
    for(int i =0; i<100; i++){
        Point2D query((rand()%100)/100,(rand()%100)/100);
        Point2D nearest = kd.nearest(query);
        std::cout << "Nearest to " << query << " is " << nearest << "\n\n";
    }
    cout<<t.elapsedTime()<<" seconds";

    return 0;
}
