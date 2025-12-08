#ifndef TOKTOK_H
#define TOKTOK_H

#include "enemy.h"

class Toktok : public Enemy {
public:
    Toktok(int x, int y, int range = 200)
        : Enemy(":/Graphics/graphics/toktok.png", x, y, range){}
};

#endif // TOKTOK_H
