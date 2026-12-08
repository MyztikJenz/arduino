#include "game.h"

void Game::drawIntro() {
    // Don't do anything if we've scrolled all the way off
    if (introTextOffset < -screen_width) {
        return;
    }
    
    u8g2->setFont(u8g2_font_micro_tr); // https://github.com/olikraus/u8g2/wiki/fntlistall
    u8g2->drawStr(introTextOffset, screen_height, "Space Game! by Jim");

    if (millis() - introTextTimestamp >= 2000) {
        introTextOffset -= 1;
    }
}

void Game::drawScore() {
    // Each character in this font is 8px wide/high
    u8g2->setFont(u8g2_font_amstrad_cpc_extended_8n); // https://github.com/olikraus/u8g2/wiki/fntlistall
    int offset = 8;
    if (score >= 10)   { offset += 8; }
    if (score >= 100)  { offset += 8; }
    if (score >= 1000) { offset += 8; }
    
    char scoreString[5] = {0};
    sprintf(scoreString, "%d", score);
    u8g2->drawStr(screen_width - offset - 1, 8, scoreString);
}

void Game::drawGameOver() {
    u8g2->setFont(u8g2_font_logisoso20_tr);
    if (gameOverOffset > 0) { gameOverOffset -= 1; }
    u8g2->drawStr(gameOverOffset, screen_height, "GAME OVER");
}

void Game::gameOverLoop() {
    // the game over screen is being drawn.
    updateStarfield();

    // Render the end-game audio before drawing the game over screen
    if (currentNote >= sizeof(endGameDurations) / sizeof(int)) {
        drawGameOver();
    }
    else {
        updateAudio();
    }
    
    drawScore();
}

void Game::setGameOver() {
    isGameOver = true;
    noTone(audioPin);
    currentNote = 0;
    lastAudioTimestamp = 0;
}

void Game::updateStarfield() {
    int laneWidth = screen_height / starfieldLanes;
    slowStarUpdateCounter += 1;
    for (int lane=0; lane<starfieldLanes; lane++) {
        if (slowStarUpdateCounter == 4) {
            slowStars[lane].x -= 1;

            if (slowStars[lane].x < 0) {
                slowStars[lane] = { .x = screen_width, .y = (int)random(lane * laneWidth, lane * laneWidth + laneWidth) };
            }
        }
        u8g2->drawPixel(slowStars[lane].x, slowStars[lane].y);
        
        fastStars[lane].x -= 3;

        if (fastStars[lane].x < 0) {
            fastStars[lane] = { .x = screen_width, .y = (int)random(lane * laneWidth, lane * laneWidth + laneWidth) };
        }
        u8g2->drawPixel(fastStars[lane].x, fastStars[lane].y);
    }

    if (slowStarUpdateCounter == 4) { slowStarUpdateCounter = 0; }
}

void Game::updateAudio() {
    if (millis() - lastAudioTimestamp < currentAudioDelay) {
        // Haven't met the threshold yet
        return;
    }

    lastAudioTimestamp = millis();

    int noteDuration = 0;
    int note = 0;
    if (isGameOver) {
        noteDuration = wholeNote / endGameDurations[currentNote];
        note = endGame[currentNote];
    }
    else {
        noteDuration = wholeNote / gameMusicDurations[currentNote];
        note = gameMusic[currentNote];
    }
    tone(audioPin, note, noteDuration);

    // We could multiply noteDuration a little to give extra space between notes, but it seems unnecessary. Could become
    // needed if we ever put notes right next to each other.
    currentAudioDelay = (unsigned long) noteDuration;

    // Last thing to do, update to the next note. Wrap-around for game music but play the end music only once.
    currentNote += 1;
    if (!isGameOver) {
        if (currentNote >= sizeof(gameMusicDurations) / sizeof(int)) {
            currentNote = 0;
        }
    }
}
