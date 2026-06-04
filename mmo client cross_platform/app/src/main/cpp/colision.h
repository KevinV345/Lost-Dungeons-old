#ifndef COLISION_H_INCLUDED
#define COLISION_H_INCLUDED
#include <cmath>


bool BallBall(float _bx1, float _by1, float _br1, float _bx2, float _by2, float _br2)
{
    // Encontramos distancia entre los 2
    float xDist = _bx1 - _bx2;   //Distancia C
    float yDist = _by1 - _by2;   // Distancia Y
    float distance = sqrt((xDist*xDist) + (yDist*yDist));  //distancia total

    // pobamos colision
    if (_br1 + _br2 > distance)
        return true;   //COlision
    else
        return false; //No lo fie
}

bool BallLine(float _bx, float _by, int _br, float _lx1, float _ly1, float _lx2, float _ly2)
{
    // Largo de la linea
    float distX = _lx1 - _lx2;
    float distY = _ly1 - _ly2;
    float lineLength = sqrt( distX*distX + distY*distY );

    // Resolvemos R
    float r = ( ( (_bx-_lx1)*(_lx2-_lx1) ) + ( (_by-_ly1)*(_ly2-_ly1) )) / pow(lineLength, 2);

    // Obtenemos el X e Y mas cercano de la linea a la esfera
    float closestX = _lx1 + r * (_lx2-_lx1);
    float closestY = _ly1 + r * (_ly2-_ly1);

    // Obtenemos distancia de este punto a la esfera
    float distToPointX = closestX - _bx;
    float distToPointY = closestY - _by;
    float distToPoint = sqrt( distToPointX*distToPointX + distToPointY*distToPointY );

    // Si la distancia es menor o igual al radio de la esfera, es colision
    if (distToPoint <= _br)
        return true;
    else
        return false;
}

bool RectBall(float x, float y, float w, float h, float cx, float cy, float r){
    x-=w/2;
    y-=h/2;
    float px = cx; // En principio son iguales
    if ( px < x ) px = x;
    if ( px > x + w ) px = x + w;
    float py = cy;
    if ( py < y ) py = y;
    if ( py > y + h ) py = y + h;
    return sqrt( (cx - px)*(cx - px) + (cy - py)*(cy - py) ) < r;
}

bool RectRect(float _rx1, float _ry1, float _rw1, float _rh1, float _rx2, float _ry2, float _rw2, float _rh2)
{
    //probamos
    if (_rx1+_rw1/2 >= _rx2-_rw2/2 && _rx1-_rw1/2 <= _rx2+_rw2/2 && _ry1+_rh1/2 >= _ry2-_rh2/2 && _ry1-_rh1/2 <= _ry2+_rh2/2)
        return true;

    return false;
}

//Teoria barycentric
bool PointTriangle(float _tx1, float _ty1, float _tx2, float _ty2, float _tx3, float _ty3, float _px, float _py)
{
    float a0 = std::abs((_tx2 - _tx1)*(_ty3 - _ty1) - (_tx3 - _tx1)*(_ty2 - _ty1));
    float a1 = std::abs((_tx1 - _px)*(_ty2 - _py) - (_tx2 - _px)*(_ty1 - _py));
    float a2 = std::abs((_tx2 - _px)*(_ty3 - _py) - (_tx3 - _px)*(_ty2 - _py));
    float a3 = std::abs((_tx3 - _px)*(_ty1 - _py) - (_tx1 - _px)*(_ty3 - _py));

    //Evaluamos
    return (std::abs(a1 + a2 + a3 - a0) <= 1 / 256);
}

bool PointBall(float _px, float _py, float _bx, float _by, float _br)
{
    //Distancia entre los dos objectos
    float xDist = _px - _bx; //Distancia en X
    float yDist = _py - _by; //Distancia en Y
    float distance = sqrt((xDist*xDist) + (yDist*yDist));  // Distancai total

    //Evaluamos
    if (_br > distance)
        return true;    //COlision
    else
        return false;
}

bool PointRect(float _px, float _py, float _rx, float _ry, float _rw, float _rh)
{
    float halfw = _rw /2.0f;
    float halfh = _rh / 2.0f;

    if(_px > _rx - halfw && _px < _rx + halfw)
        if(_py > _ry - halfh && _py < _ry + halfh)
            return true;

    return false;
}

bool PointPoint(float _x1, float _y1, float _x2, float _y2)
{
    if (_x1 == _x2 && _y1 == _y2)
      return true;

    return false;
}

bool PointLine(float _px, float _py, float _lx1, float _ly1, float _lx2, float _ly2)
{
    //Obtenemos pendiente de la linea
    float lineSlope = (_ly2 - _ly1)/(_lx2 - _lx1);

    //Obtenemos pendiente entre punto y la linea
    float pointSlope = (_ly2 - _py)/(_lx2 - _px);

    //Si las pendientes son iguales, el punto esta en la linea
    if (lineSlope == pointSlope)
        return true;

    return false;
}

bool LineLine(float _x1, float _y1, float _x2, float _y2, float _x3, float _y3, float _x4, float _y4)
{
    // Encontrar uA y uB
    float uA = ( (_x4-_x3)*(_y1-_y3) - (_y4-_y3)*(_x1-_x3)) / ((_y4-_y3)*(_x2-_x1) - (_x4-_x3)*(_y2-_y1) );
    float uB = ( (_x2-_x1)*(_y1-_y3) - (_y2-_y1)*(_x1-_x3)) / ((_y4-_y3)*(_x2-_x1) - (_x4-_x3)*(_y2-_y1) );

    if (uA >= 0 && uA <= 1 && uB >= 0 && uB <= 1)
        return true;

    return false;
}







#endif // COLISION_H_INCLUDED
