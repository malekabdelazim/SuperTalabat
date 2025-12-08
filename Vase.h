#ifndef VASE_H
#define VASE_H
#include "enemy.h"


class Vase : public Enemy {
public:
    Vase(int x, int y) : Enemy(":/Graphics/graphics/vase.png", x, y, 0){}
};
#endif // VASE_H
