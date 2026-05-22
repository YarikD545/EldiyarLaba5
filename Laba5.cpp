#include <iostream>
using namespace std;

class Point {
private:
    double x;
    double y;

public:
  
    Point() {
        x = 0;
        y = 0;
    }

    Point(double xCoord, double yCoord) {
        x = xCoord;
        y = yCoord;
    }

   
    double getX() {
        return x;
    }

    double getY() {
        return y;
    }

    
    void setX(double newX) {
        x = newX;
    }

    void setY(double newY) {
        y = newY;
    }

     
    void moveUp(double units) {
        y += units;
    }

    void moveDown(double units) {
        y -= units;
    }

    void moveLeft(double units) {
        x -= units;
    }

    void moveRight(double units) {
        x += units;
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    Point p1;                    
    Point p2(3, 5);              

    p1.moveDown(4);
    p1.moveLeft(3);
    p2.moveRight(2);          
    p2.moveUp(7);              

    cout << p1.getX() << " " << p1.getY() << endl;
    cout << p2.getX() << " " << p2.getY() << endl;
    
    return 0;

}