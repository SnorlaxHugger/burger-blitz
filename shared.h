#pragma once
// shared.h
#ifndef SHARED_H
#define SHARED_H

extern float pDiameter;
extern float pRadius;
extern float pSpeed;

extern bool player2Immobile;
extern bool player1Immobile;

extern bool player2hunger;
extern bool player1hunger;

extern bool player1SpeedDbl;
extern bool player2SpeedDbl;

extern bool player1SaboHunger;
extern bool player2SaboHunger;

extern bool player1cubeA;
extern bool player2cubeA;

extern bool player1eat;
extern bool player2eat;

extern bool songPlayed;

extern int HungryCubeAbility;

extern float speedModTimer;
extern float hungerSabotageTimer;
extern float cubetimer;
extern float immobilizationTimer;
extern float immobilizationTimer1;
extern float eatTimer;

extern const float immobilizationDuration;
extern const float abilityDuration;
extern const float abilityDuration2;
extern const float eatduration;

extern int player1Score;

#endif // SHARED_H

