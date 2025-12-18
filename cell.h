//this will contain the cell struct (coordinates)

#ifndef CELL_H
#define CELL_H

struct cell {
    int x;
    int y;
    
    bool operator <(const cell &  cell)
    const{
        if( (x<cell.x) || (x == cell.x && y<cell.y ))
        {
            return true;
        }
        else return false;
    }
    bool operator ==(const cell &  cell)
    const{
        if (x == cell.x && y == cell.y)
        {
            return true;
        }
        else return false;
    }

};

#endif;

