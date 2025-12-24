#include <iostream>
#include <graphics.h>
#include <unistd.h>
#include <ctime>
#include <math.h>


int gd = DETECT, gm;
int multiplier = 6;
float t = 0.0;
char buffer[6][32];
int ret;

float MAX = 900.0;
float MIN = 0.0;
float FIX;

unsigned dt = 10000;
float dts = dt / 1000000.0;
float kp = 10.0;
float ki = 0.0;
float kd = 1.0;

float error = 1.0;
float error_old = error;
int k = 100;
float position = 0.0;
float derivate;
float point;
float temp;


void funzione(unsigned start_X, unsigned start_Y, float pos, float size) {
	int x_ora, y_ora, x_old, y_old;
	x_ora = x_old = start_X;
	y_ora = y_old = start_Y;
	for (float i = -1; i < 1; i+=0.01) {
		x_ora = start_X + (i+1)*180;
		y_ora = start_Y + sin(multiplier*i + pos)*180*sqrt(1.0-i*i)*size;
		line(x_old, y_old, x_ora, y_ora);
		x_old = x_ora;
		y_old = y_ora;
	}
	
	return;
}

float check(float input) {
	return 1.0 / (pow(input - FIX, 2) + 1.0);
}

float clampf(float input, float minimum, float maximum) {
	if (input > maximum) {
		return maximum;
	} else if (input < minimum) {
		return minimum;
	}
	
	return input;
}


int main() {
	srand(time(NULL));
	initgraph(&gd, &gm, (char*)"");
	settextstyle(COMPLEX_FONT, HORIZ_DIR, 1);
	circle(320, 240, 182);
	circle(320, 240, 200);
	
	FIX = (rand()%1000)/1000.0*(MAX-MIN)+MIN;
	
	while (true) {
		/*
		if (derivate == 0.0) {
			FIX = (rand()%1000)/1000.0*(MAX-MIN)+MIN;
			position = 0.0;
		}*/
		
		point = check(position);
		
		ret = snprintf(buffer[0], sizeof buffer[0], "OFF [%+07.2f]", position);
		ret = snprintf(buffer[1], sizeof buffer[1], "SPD [%+04d.00]", k);
		ret = snprintf(buffer[2], sizeof buffer[2], "PRC [%06.2f%1s]", point*100.0, "%");
		ret = snprintf(buffer[3], sizeof buffer[3], "> %-8s", derivate != 0.0 ? "Calib..." : "Fixed!");
		//ret = snprintf(buffer[4], sizeof buffer[4], "P: %5.2f | D: %5.2f", kp*error, kd*derivate);
		//ret = snprintf(buffer[5], sizeof buffer[5], "ACT [%+07.2f]", FIX);
		
		outtextxy(20, 20, buffer[0]);
		outtextxy(20, 40, buffer[1]);
		outtextxy(20, 60, buffer[2]);
		outtextxy(20, 80, buffer[3]);
		//outtextxy(20, 460, buffer[4]);
		//outtextxy(20, 100, buffer[5]);
		
		funzione(140, 240, t, point);
		setcolor(BLACK);
		usleep(dt);
		funzione(140, 240, t, point);
		setcolor(WHITE);
		
		t = t >= 2*M_PI ? 0.0 : t+0.1;
		
		position = (position > MAX) ? MAX : (position < MIN ? MIN : position + k * dts);
		error = 1.0 - point;
		temp = error_old - error;
		derivate = (error_old - error) / dts;
		k = (kp * error + kd * derivate);
		k = k > 100 ? 100 : (k < -100 ? -100 : k);
		error_old = error;
	}
	
	getch();
	closegraph();
	
	return 0;
}
