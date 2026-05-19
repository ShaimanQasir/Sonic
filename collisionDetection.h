#pragma once
#include <iostream>
#include <cmath>
#include "utilities.h"
#include "levelManager.h"
using namespace std;

// Return values:
// 0 = No collision
// 1 = Left
// 2 = Right
// 3 = Top
// 4 = Bottom

int isColliding(const sf::IntRect& rect1, const sf::IntRect& rect2, float velocityX = 0, float velocityY = 0) {
    int movedLeft = rect1.left + velocityX;
    int movedTop = rect1.top + velocityY;
    int movedRight = rect1.left + rect1.width + velocityX;
    int movedBottom = rect1.top + rect1.height + velocityY;

    int rect2Right = rect2.left + rect2.width;
    int rect2Bottom = rect2.top + rect2.height;

    //Check basic AABB collision
    if (rect1.left + velocityX <= rect2.left + rect2.width &&
        rect1.left + rect1.width + velocityX >= rect2.left &&
        rect1.top + velocityY <= rect2.top + rect2.height &&
        rect1.top + rect1.height + velocityY >= rect2.top) {

        //Calculate overlap area
        int overlapWidth = std::min(movedRight, rect2Right) - std::max(movedLeft, rect2.left);
        int overlapHeight = std::min(movedBottom, rect2Bottom) - std::max(movedTop, rect2.top);

        //Ignore 1-pixel corner collisions
        if (overlapWidth <= 1 && overlapHeight <= 1) return 0;

        int overlapLeft = abs(movedRight - rect2.left);
        int overlapRight = abs(rect2Right - movedLeft);
        int overlapTop = abs(movedBottom - rect2.top);
        int overlapBottom = abs(rect2Bottom - movedTop);

        int minOverlap = overlapLeft;
        int collisionSide = 1;

        if (overlapRight < minOverlap) {
            minOverlap = overlapRight;
            collisionSide = 2;
        }
        if (overlapTop < minOverlap) {
            minOverlap = overlapTop;
            collisionSide = 3;
        }
        if (overlapBottom < minOverlap) {
            minOverlap = overlapBottom;
            collisionSide = 4;
        }

        return collisionSide;
    }

    return 0; //No collision
}

int* checkTileCollision(const IntRect& rect, const BlockIndex& index, Level* level, float scroll, float velocityX, float velocityY) {

    int* collType = new int[10]();

    for (int dy = -1; dy < 3; dy++) {
        for (int dx = -1; dx < 3; dx++) {
            int bX = index.blockX + dx;
            int bY = index.blockY + dy;
            int cIdx = index.chunkIndex;

            if (bX >= 10) {
                cIdx++;
                bX -= 10;
            }
            else if (bX < 0) {
                cIdx--;
                bX += 10;
            }

            if (cIdx >= level->getSize() || bY < 0 || bY >= 14)
                continue;

            int blockX = (cIdx * 10 + bX) * 64 - scroll * 2;
            int blockY = bY * 64;

            int Btype = level->getChunks()[cIdx]->getBlocks()[bY][bX].getType();

            if (Btype != 1 && Btype != 4 && Btype != 6 && Btype != 8 && Btype != 11 && Btype != 9 && Btype != 7 && Btype != 14 && Btype != 15 && Btype != 16 && Btype != 12 && Btype != 17)
                continue;

            int coll = isColliding(rect, IntRect(blockX, blockY, 64, 64), velocityX, velocityY);


            if (coll) {
                if (Btype == 4 || Btype == 7 || Btype == 11) {
                    level->getChunks()[cIdx]->getBlocks()[bY][bX].setType(0);
                    if (Btype == 4) {
                        collType[4] = 1;
                    }
                    else if (Btype == 11) {
                        collType[5] = 1;
                    }
                    else if (Btype == 7) {
                        collType[6] = 1;
                    }
                    continue;
                }

                else if (Btype == 8 && coll == 3) collType[7] = 1;
                else if (Btype == 12 && coll == 1) collType[8] = 1;
                else if (Btype == 17) collType[9] = 1;

                switch (coll) {
                case 1:
                    collType[0] = 1;
                    break;
                case 2:
                    collType[1] = 1;
                    break;
                case 3:
                    collType[2] = 1;
                    break;
                case 4:
                    if (Btype == 6) break;
                    collType[3] = 1;
                    break;
                default:
                    break;
                }
            }
        }
    }

    return collType;
}

//Implementing for crawling enemies for now
int playerEnemyCollision(const IntRect& playerRect, const IntRect& enemyRect, float velocityX, float velocityY) {
    if (isColliding(playerRect, enemyRect, velocityX, velocityY) == 3) { //i.e. if player is on top of enemy
        return 1;
    }
    else if (isColliding(playerRect, enemyRect, velocityX, velocityY) == 4 ||
        isColliding(playerRect, enemyRect, velocityX, velocityY) == 1 ||           //Any other collision
        isColliding(playerRect, enemyRect, velocityX, velocityY) == 2 ||
        isColliding(playerRect, enemyRect, velocityX, velocityY) == 3) {
        return 2;
    }
    return -1; //No collision
}
