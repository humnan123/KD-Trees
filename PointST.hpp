#pragma once

#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <map>
#include "Point2D.hpp"
#include "RectHV.hpp"
using namespace std;

template<typename Value>
class PointST{
    map<Point2D, Value>pst;
    using iterator =  typename map<Point2D, Value>::const_iterator;
    public:

    PointST(){}

    bool empty()const{
        return pst.empty();
    }
    int size()const{
        return pst.size();
    }
    void put(const Point2D& p, const Value& val){
        pst[p]=val;
    }
    Value& get(const Point2D& p){
        assert(pst.find(p)!=pst.end());
        return pst[p];
     }
    Value& operator[](const Point2D& p){
        assert(pst.find(p)!=pst.end());
        return pst[p];     
    }
    bool contains(const Point2D& p)const{
        return pst.find(p)!=pst.end();
    }
    vector<Point2D> range(const RectHV& rect)const{
        vector<Point2D>x;
        auto it = pst.begin();
        while(it!=pst.end()){
            if(rect.contains(it->first))x.push_back(it->first);
            it++;
        }
        return x;
    }
    Point2D nearest(const Point2D& p)const{
        if(pst.empty())throw runtime_error("empty pst");
        auto it = pst.begin();
        Point2D x = it->first;
        double d = p.distanceSquaredTo(x);
        it++;
        while(it!=pst.end()){
            if(p.distanceSquaredTo(it->first)<d){
                x=it->first;
                d=p.distanceSquaredTo(it->first);
            }
            it++;
        }
        return x;
     }
    PointST::iterator begin() const {
        return pst.begin();
    }
    PointST::iterator end()const{
        return pst.end();
    }
};