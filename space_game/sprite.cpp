#include <Arduino.h>
#include <U8g2lib.h>
#include "sprite.h"
#include "game.h"
#include "game_sprites.h"

bool Sprite::collidesWith(Sprite *other) {
    int x_overlap = max(0, min(this->location.x + this->width, other->location.x + other->width) - max(this->location.x, other->location.x));
    int y_overlap = max(0, min(this->location.y + this->height, other->location.y + other->height) - max(this->location.y, other->location.y));
    return (x_overlap > 0 && y_overlap > 0);
}

void Sprite::draw() {
    game->u8g2->drawXBM(location.x, location.y, width, height, this->bits());
}

const char * Sprite::bits() {
//    assert(0, "We should never be calling Sprite::bits()");
    Serial.println("We should never be calling Sprite::bits()");
    return {0};
}

/* 
 *  Ship Implementation
 */

void Ship::fireMissile() {
    if (missileActive) {
        return; // Don't file another missile if one is already going.
    }
    missileActive = true;
    int xOffset = this->location.x + this->width - 3;
    int yOffset = this->location.y + floor(this->height / 2) - floor(missile->height / 2);
    missile->location = {xOffset, yOffset};
}

/*
 * Alien Implementation
 */
 
void Alien::randomPosition(bool rightAlign) {
    if (rightAlign) {
        location.x = screen_width - width;
    }
    else {
        location.x = 0 - width;
    }
    location.y = (int)random(0, screen_height - height);
}

void Alien::resetAttack() {
    alienDestroyed = false;
    randomPosition(!attackFromLeft);
}
