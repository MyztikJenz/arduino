#ifndef GAME_SPRITES_H
#define GAME_SPRITES_H

#include "sprite.h"
#include "game.h"

// C++ does not allow flexible arrays. But C happily does, so shove all the sprite data here.
extern "C" {
#define ship_xbm_width 16
#define ship_xbm_height 9
static char ship_xbm_bits[] = {
   0x1F, 0x00, 0x06, 0x0F, 0x8C, 0x19, 0xFA, 0x3F, 0xFD, 0xF3, 0xFA, 0x3F,
   0x8C, 0x19, 0x06, 0x0F, 0x1F, 0x00 };

#define missile_xbm_width 7
#define missile_xbm_height 3
static char missile_xbm_bits[] = {
   0x35, 0x7A, 0x35 };

#define alien_xbm_width 8
#define alien_xbm_height 8
static char alien_xbm_bits[] = {
   0x81, 0x7E, 0x6A, 0xFF, 0xFF, 0x7E, 0x14, 0x14 };

static char alien_destroyed_xbm_bits[] = {
   0x85, 0x52, 0x98, 0x26, 0x64, 0x19, 0x4A, 0xA1 };

} // extern "C"

class Missile : public Sprite {

  public:
    Missile() : Sprite(missile_xbm_width, missile_xbm_height) { }

    const char *bits() { return missile_xbm_bits; }
};

class Ship : public Sprite {

  public:
    bool missileActive = false;
    Missile *missile;
    Ship() : Sprite(ship_xbm_width, ship_xbm_height) {
        // Initially position the ship 1/4 of the way off the left and directly in the middle height-wise.
        location = { (int)screen_width / 4, (int)screen_height / 2 - height / 2 };
        missile = new Missile();
    }

    const char *bits() { return ship_xbm_bits; }

    void fireMissile();

    void draw() {
        if (missileActive) {
            missile->draw();
        }
        Sprite::draw();
    }
};

class Alien : public Sprite {
  public:
    bool alienDestroyed = false;
    bool attackFromLeft = false;
  
    Alien() : Sprite(alien_xbm_width, alien_xbm_height) { }

    const char *bits() {
        return (alienDestroyed) ? alien_destroyed_xbm_bits : alien_xbm_bits;
    }

    void randomPosition(bool rightAlign=true);
    void resetAttack();
};

#endif
