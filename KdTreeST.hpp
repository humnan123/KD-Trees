#pragma once

#include <iostream>
#include <queue>
#include <cassert>
#include <vector>
#include <utility>
#include <string>
#include "Point2D.hpp"
#include "RectHV.hpp"
using namespace std;

template<typename Value>
class KdTreeST{
    struct node{
        Point2D pt;
        RectHV rec;
        Value val;
        node* right;
        node* left;
        node(Point2D P,Value v, RectHV r): pt(P), val(v), left(nullptr), right(nullptr), rec(r) {}
    };
    node* root;
    int s;

    Value& get(node* n, const Point2D& p, bool hor){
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

    node* put(node* n, const Point2D& p,Value val, bool hor, RectHV r){
        if (n == nullptr) {s++; return new node(p, val, r);}
        if(n->pt==p){n->val =val; return n;}
        if(hor){
            if(p.x() < n->pt.x()) n->left = put(n->left, p, val, 0,RectHV(r.xmin(),r.ymin(),n->pt.x(),r.ymax()));
            else n->right = put(n->right, p, val,0, RectHV(n->pt.x(),r.ymin(),r.xmax(),r.ymax()));
        }
        else {
            if(p.y() < n->pt.y()) n->left = put(n->left, p, val, 1,RectHV(r.xmin(),r.ymin(),r.xmax(),n->pt.y()));
            else n->right = put(n->right, p, val, 1, RectHV(r.xmin(),n->pt.y(),r.xmax(),r.ymax()));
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

    vector<Point2D> range(node* n, const RectHV& r,vector<Point2D>& vec)const{
        if(n==nullptr)return vec;
        if(!r.intersects(n->rec))return vec;
        if(r.contains(n->pt))vec.push_back(n->pt);
        vec=range(n->left,r,vec);
        vec=range(n->right,r,vec);
        return vec;
    }

    Point2D nearest(node* x,const Point2D& p, Point2D res)const{
        if(x==NULL)return res;
        if(p.distanceSquaredTo(res)<x->rec.distanceSquaredTo(p))return res;
        if(p.distanceSquaredTo(res)>p.distanceSquaredTo(x->pt))res=x->pt;
        if(x->left&&x->left->rec.contains(p))res=nearest(x->left,p,res);
        else res=nearest(x->right,p,res);
        res=nearest(x->left,p,res);
        res=nearest(x->right,p,res);
        return res;
    }

    public:

    KdTreeST(){root =NULL; s=0;}

    bool empty()const{
        return root==NULL;
    }
    int size()const{
        return s;
    }
    void put(const Point2D& p, const Value& val){
        root =put(root,p,val,1,RectHV(-numeric_limits<double>::infinity(), -numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()));
    }
    Value& get(const Point2D& p){
        return get(root,p,1);
    }
    Value& operator[](const Point2D& p){
        return get(p);           
    }
    bool contains(const Point2D& p)const{
        return contains(root,p,1);  
    }
    vector<Point2D> range(const RectHV& rect)const{
        vector<Point2D>vec;
        return range(root,rect,vec);
    }
    Point2D nearest(const Point2D& p)const{
        if (root==NULL)throw runtime_error("empty tree");
        return nearest(root,p, root->pt);
    }
 class iterator {
        queue<node*>q;
        mutable pair<Point2D, Value> curr{ Point2D(0,0), Value() };
        public:
        iterator(node* r){if(r)q.push(r);}; 
        iterator &operator++(){
            node* n = q.front();
            q.pop();
            if (n->left) q.push(n->left);
            if (n->right) q.push(n->right);
            return *this;
        }
        pair<Point2D, Value> operator*() const { node* n = q.front(); return {n->pt, n->val}; }
        pair<Point2D, Value>* operator->() const {node* n = q.front(); curr = {n->pt, n->val}; return &curr;}
        bool operator!=(const iterator& other) const{return q!=other.q;}
 };
         iterator begin() const {return iterator(root); }
        iterator end()const{return iterator(nullptr);}

};