#pragma once

#include <iostream>
#include <queue>
#include <cassert>
#include <vector>
#include <string>
#include "Point2D.hpp"
#include "RectHV.hpp"
using namespace std;

template<typename value>
class Kd2{
    struct node{
        Point2D pt;
        value val;
        node* right;
        node* left;
        node(Point2D P,value v): pt(P), val(v), left(nullptr), right(nullptr) {}
    };
    node* root;
    int s;

    value& get(node* n, const Point2D& p, bool hor){
        if (n == nullptr) throw runtime_error("value not present");
        if(n->pt==p)return n->val;
        if(hor){
            if(p.x() < n->pt.x()) return get(n->left, p,0);
            else return get(n->right, p,0);
        }
        else {
            if(p.y() < n->pt.y()) return get(n->left, p,1);
            else return get(n->right, p,1);
        }
     }

    node* put(node* n, const Point2D& p,value val, bool hor){
        if (n == nullptr) {s++; return new node(p, val);}
        if(n->pt==p){n->val =val; return n;}
        if(hor){
            if(p.x() < n->pt.x()) n->left = put(n->left, p, val, 0);
            else n->right = put(n->right, p, val,0);
        }
        else {
            if(p.y() < n->pt.y()) n->left = put(n->left, p, val, 1);
            else n->right = put(n->right, p, val, 1);
        }
        return n;
     }

    bool contains(node* n, const Point2D& p, bool hor)const{
        if (n == nullptr) return false;
        if(n->pt ==p)return true;
        if(hor){
            if(p.x() < n->pt.x()) return contains(n->left, p,0);
            else  return contains(n->right, p,0);
        }
        else {
            if(p.y() < n->pt.y()) return contains(n->left, p,1);
            else return contains(n->right, p,1);
        }   
        return false;     
    }

    vector<Point2D> range(node* n, const RectHV& rec,vector<Point2D>& vec, RectHV rn, bool hor)const{
        if(n==nullptr)return vec;
        if(!rn.intersects(rec))return vec;
        if(rec.contains(n->pt))vec.push_back(n->pt);
        vec=range(n->left,rec,vec, hor?RectHV(rn.xmin(),rn.ymin(),n->pt.x(),rn.ymax()):RectHV(rn.xmin(),rn.ymin(),rn.xmax(),n->pt.y()),hor?0:1);
        vec=range(n->right,rec,vec, hor?RectHV(n->pt.x(),rn.ymin(),rn.xmax(),rn.ymax()):RectHV(rn.xmin(),rn.ymin(),rn.xmax(),n->pt.y()),hor?0:1);
        return vec;
    }

    Point2D nearest(node* n,const Point2D& p, Point2D res, RectHV r, bool hor)const{
        if(n==NULL)return res;
        if(p.distanceSquaredTo(res)<r.distanceSquaredTo(p))return res;
        if(p.distanceSquaredTo(res)>p.distanceSquaredTo(n->pt))res=n->pt;
        RectHV rl =hor?RectHV(r.xmin(),r.ymin(),n->pt.x(),r.ymax()):RectHV(r.xmin(),r.ymin(),r.xmax(),n->pt.y());
        if(rl.contains(p))res=nearest(n->left,p,res, rl,hor?0:1);
        else res=nearest(n->right,p,res, hor?RectHV(n->pt.x(),r.ymin(),r.xmax(),r.ymax()):RectHV(r.xmin(),n->pt.y(),r.xmax(),r.ymax()),hor?0:1);
        res=nearest(n->left,p,res, hor?RectHV(r.xmin(),r.ymin(),n->pt.x(),r.ymax()):RectHV(r.xmin(),r.ymin(),r.xmax(),n->pt.y()),hor?0:1);
        res=nearest(n->right,p,res, hor?RectHV(n->pt.x(),r.ymin(),r.xmax(),r.ymax()):RectHV(r.xmin(),n->pt.y(),r.xmax(),r.ymax()),hor?0:1);
        return res;
    }

    public:

    Kd2(){root =NULL; s=0;}

    bool empty()const{
        return root==NULL;
    }
    int size()const{
        return s;
    }
    void put(const Point2D& p, const value& val){
        root =put(root,p,val,1);
    }
    value& get(const Point2D& p){
        return get(root,p,1);
    }
    value& operator[](const Point2D& p){
        return get(p);           
    }
    bool contains(const Point2D& p)const{
        return contains(root,p,1);  
    }
    vector<Point2D> range(const RectHV& rect)const{
        vector<Point2D>vec;
        return range(root,rect,vec,RectHV(-numeric_limits<double>::infinity(), -numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()),0);
    }
    Point2D nearest(const Point2D& p)const{
        if (root==NULL)throw runtime_error("empty tree");
        return nearest(root,p, root->pt,RectHV(-numeric_limits<double>::infinity(), -numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()),0);
    }
    class iterator {
        queue<node*>q;
        mutable pair<Point2D, value> curr{ Point2D(0,0), value() };
        public:
        iterator(node* r){if(r)q.push(r);}; 
        iterator &operator++(){
            node* n = q.front();
            q.pop();
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
            return *this;
        }
        pair<Point2D, value> operator*() const { node* n = q.front(); return {n->pt, n->val}; }
        pair<Point2D, value>* operator->() const {node* n = q.front(); curr = {n->pt, n->val}; return &curr;}
        bool operator!=(const iterator& other) const{return q!=other.q;}
    };
        iterator begin() const {return iterator(root); }
        iterator end()const{return iterator(nullptr);}
};