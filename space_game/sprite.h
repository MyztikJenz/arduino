#include "types.h"
#include <U8g2lib.h>

#ifndef SPRITE_H
#define SPRITE_H


class Sprite {
    
  protected:
    Sprite(int w, int h) {
        width = w;
        height = h;
    }
  public:  
    int width = 0;
    int height = 0;
    Point location = {.x = 0, .y = 0};
    bool collidesWith(Sprite *);
    virtual void draw();
    virtual const char *bits();
};

#endif SPRITE_H
