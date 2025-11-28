#ifndef FLOOR_H
#define FLOOR_H
class Floor : public GameObject {
public:
    // When created, it loads the block image immediately
    Floor() {
        initGraphics(":/Graphics/graphics/floor.png"); }
    void update() override {} // Blocks don't move, so update is empty
};
#endif // FLOOR_H
