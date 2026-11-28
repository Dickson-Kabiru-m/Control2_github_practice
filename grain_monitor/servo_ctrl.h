#pragma once
void servoBegin();
void servoSet(bool open);        // open = aeration vent open
void servoWriteAngle(int angle); // raw angle (for tuning)
