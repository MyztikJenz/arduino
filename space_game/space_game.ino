#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>
#include <Wire.h>
#include "types.h"
#include "sprite.h"
#include "game_sprites.h"
#include "game.h"
#include "wiinunchuck.h"
//
// Space Game
// Blow up aliens! On a tiny, horribly impractical screen!
//
// Arduino Duemilanove or Diecimila
////////////////////////////////////////////////////////////////////////////////////////////

Game *game;
Ship ship = Ship();
Alien *alien1 = new Alien();
Alien *alien2; // gets instantiated only if needed

// Software reset of the Arduino
void (* resetFunc) (void) = 0;

void setup() {
    randomSeed(analogRead(0)); // pin0 need not be connected
    Serial.begin(57600);

    pinMode(audioPin, OUTPUT);

    game = new Game();
    game->setup();

    alien1->randomPosition();

    nunchuk_init();
    delay(250);
    while (!nunchuk_get_data()) { // loop until Wii Nunchuk is connected to Nunchucky
        nunchuk_init();
        Serial.println("waiting for nunchuck");
        delay(250);
        nunchuk_get_data();
    }

    noInterrupts();
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = 31250;
    TCCR1B |= (1 << WGM12); // CTC mode
    TCCR1B |= (1 << CS12); // 256 prescaler
    TIMSK1 |= (1 << OCIE1A); // enable timer compare interrupt
    interrupts(); // enable all interrupts
}


void loop() {
    if (game->isGameOver) {
        game->u8g2->clearBuffer();

        ship.draw();
        alien1->draw();
        if (alien2) { alien2->draw(); }
        game->gameOverLoop();

        game->u8g2->sendBuffer();

        // When the game is over, pressing both C and Z buttons together resets the board.
        if (nunchuk_get_data() && nunchuk_cbutton() && nunchuk_zbutton()) {
            resetFunc();
        }
        
        return;
    }
    
    if (nunchuk_get_data()) {
        int cState = nunchuk_cbutton();
        if (cState) {
            ship.fireMissile();
        }
    
        int xPos = nunchuk_cjoy_x();
        int yPos = nunchuk_cjoy_y();
    
        if (xPos < -10) {
            if (ship.location.x > 0) { ship.location.x -= 1; }
        }
    
        if (xPos > 10) {
            if (ship.location.x < screen_width - ship.width) { ship.location.x += 1; }
        }
    
        // Pushing up on the Wii stick is reported as a negative number (cartesian)
        if (yPos > 10) {
            if (ship.location.y > 0) { ship.location.y -= 1; }
        }
    
        if (yPos < -10) {
            if (ship.location.y < screen_height - ship.height) { ship.location.y += 1; }
        }
    }
    
    if (alien1->alienDestroyed == false) {
        alien1->location.x -= 1;
    
        if (game->score >= gameGetsHarderAt + 5) { // Faster!
            alien1->location.x -= 1;
        }

        if (alien1->location.x < -alien1->width) {
            alien1->randomPosition();
        }
    }

    if (game->score >= gameGetsHarderAt) {
        if (!alien2) {
            alien2 = new Alien();
            alien2->attackFromLeft = true;
        }
        if (alien2->location.x > screen_width) { alien2->randomPosition(false); }
        if (alien2->alienDestroyed == false) { alien2->location.x += 1; }
    }
    
    if (ship.missileActive) {
        ship.missile->location.x += 2;
    
        // Did the missle hit anything or go off the screen?
        if (ship.missile->location.x + ship.missile->width >= screen_width) {
            ship.missileActive = false;
        }
    
        // Check to see if the missile has destroyed the alien, but only if the alien isn't already dead. No double scoring here!
        if (alien1->alienDestroyed == false) {
            if (ship.missile->collidesWith(alien1)) {
                  ship.missileActive = false;
                  alien1->alienDestroyed = true;
                  game->score += 1;
            }
        }

        if (alien2 && alien2->alienDestroyed == false) {
            if (ship.missile->collidesWith(alien2)) {
                  ship.missileActive = false;
                  alien2->alienDestroyed = true;
                  game->score += 1;
            }
        }
    }

    game->updateAudio();
    game->u8g2->clearBuffer();
    
    // Did the ship and alien collide? If so, we're done.
    if (alien1->alienDestroyed == false && ship.collidesWith(alien1) ||
        (alien2 && alien2->alienDestroyed == false && ship.collidesWith(alien2))) {
        game->setGameOver();
    }
    else {
        game->updateStarfield();
        ship.draw();
        alien1->draw();
        if (alien2) { alien2->draw(); }
        game->drawScore();
    }

    game->drawIntro();
    game->u8g2->sendBuffer();
}

ISR(TIMER1_COMPA_vect) {
      // When the timer fires, reset any destroyed aliens.
      if (alien1->alienDestroyed) {
          alien1->resetAttack();
      }
      if (alien2 && alien2->alienDestroyed) {
          alien2->resetAttack();
      }
}
