#include "types.h"
#include <U8g2lib.h>
#include <Wire.h>
#include "pitches.h"

#ifndef GAME_H
#define GAME_H

#define screen_width        128
#define screen_height       32
#define starfieldLanes      4
#define audioPin            9
#define gameGetsHarderAt    15 // Score at which the game, uh... gets harder.

class Game {
  private:
    int gameOverOffset;
    int introTextTimestamp;
    int introTextOffset = 0;
    Point slowStars[starfieldLanes] = { {0,0},{0,0},{0,0},{0,0} };
    Point fastStars[starfieldLanes] = { {0,0},{0,0},{0,0},{0,0} };
    int slowStarUpdateCounter = 0;
    unsigned long lastAudioTimestamp = 0;
    unsigned long currentAudioDelay = 0;
    int currentNote = 0;
    int tempo = 120; // Bigger numbers, faster audio
    int wholeNote = 0;
    int gameMusic[31] = {
        NOTE_E2, 0, NOTE_D2, 0, NOTE_E2, 0, NOTE_F2, 0, NOTE_F2, 0,
        NOTE_E2, 0, NOTE_D2, 0, NOTE_E2, 0, NOTE_F2, 0, NOTE_F2, 0,
        NOTE_E2, 0, NOTE_D2, 0, NOTE_E2, 0, NOTE_F2, 0, NOTE_F2, 0,
        NOTE_E2
    };
    int gameMusicDurations[31] = {
        8, 8, 8, 8, 8, 16, 16, 16, 16, 8,
        8, 8, 8, 8, 8, 16, 16, 16, 16, 8,
        8, 8, 8, 8, 8, 16, 16, 16, 16, 8,
        1
    };
    int endGame[9] = {
        NOTE_F2, NOTE_FS2, NOTE_F2, NOTE_FS2, NOTE_E1, 0, NOTE_D1, 0, NOTE_C1 
    };
    int endGameDurations[9] = {
        8, 8, 8, 8, 8, 8, 8, 8, 1
    };

  public:
    U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C *u8g2;
    int score = 0;
    bool isGameOver = false;
    
    Game() {
        u8g2 = new U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C(U8G2_R0);
        gameOverOffset = screen_width;
        Serial.println("hello");

        int laneWidth = screen_height / starfieldLanes;
        for (int lane=0; lane<starfieldLanes; lane++) {
            slowStars[lane] = { .x = (int)random(0, screen_width), 
                                .y = (int)random(lane * laneWidth, lane * laneWidth + laneWidth) };
            fastStars[lane] = { .x = (int)random(0, screen_width), 
                                .y = (int)random(lane * laneWidth, lane * laneWidth + laneWidth) };
        }

        // I don't know the significance of 60000 or 4 is, yet. Got it from here:
        // https://github.com/robsoncouto/arduino-songs/blob/master/zeldaslullaby/zeldaslullaby.ino
        wholeNote = (60000 * 4) / tempo;

        introTextTimestamp = millis();
    }

    void setup() {
        u8g2->begin();
    }

    void drawIntro();
    void drawScore();
    void drawGameOver();
    void setGameOver();
    void gameOverLoop();
    void updateStarfield();
    void updateAudio();
};

// This is our global instance of "game", it gets instantiated in setup().
extern Game *game;

#endif GAME_H
