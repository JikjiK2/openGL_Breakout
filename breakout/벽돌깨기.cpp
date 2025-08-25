#include <windows.h>
#include <gl/gl.h>
#include <gl/glut.h>
#include <math.h>
#include <string>

using namespace std;

#define	width 			400
#define	height			500
#define	PI				3.1415
#define	polygon_num		50
#define helpSz			220		//	도움말 가로길이

int		left = 0;
int		bottom = 0;

float	moving_ball_radius;
int		brick_count;
int		brick_U = 0;

// 벽돌 W x H
float	brickW = 35;
float	brickH = 35;

// 플레이어 W x H
float	playerW = 100;
float	playerH = 10;

// 키보드 입력시 움직이는 거리
float	playX = 20;
float	playY = 20;

// 시작, 끝 화면 출력용
int		homex = 0;
int		endx = 0;

//스테이지 공 움직이기 시작
int		start;

// 상하 반전
int		refect = -1;
int		refectNum = 0;

// 스테이지 클리어 유무
int		stageClear[2] = { 0 };
int		stageNum = 1;

// 공 속도
float	colvel;

// 시작, 끝 화면 깜빡임용
int		a = 0;

typedef struct _Point {
	float	x;
	float	y;
} Point;

typedef struct _Brick {
	float	x;
	float	y;
	int		col = 1;
	int		color = 0;
} Brick;

Brick	brickCp[30], brickSp;

Point	moving_ball, velocity;
Point	player, player2;

void MyReshape(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(left, left + width + helpSz, bottom, bottom + height);
}

void init(void) {

	start = 1;
	moving_ball_radius = 10.0;
	velocity.x = 0.0;
	velocity.y = 0.0;

	if (refect == 1) {
		player2.x = width / 2;
		player2.y = height - (playerH / 2 + 3);
		moving_ball.x = width / 2;
		moving_ball.y = height - (playerH / 2) - 10 - moving_ball_radius;
		return;
	}
	else {
		player.x = width / 2;
		player.y = playerH / 2 + 3;
		moving_ball.x = width / 2;
		moving_ball.y = playerH + 3 + moving_ball_radius;
		if (refectNum == 2) {
			refectNum = 0;
			return;
		}
	}
	if (stageNum == 2) {
		player2.x = width / 2;
		player2.y = height - (playerH / 2 + 3);
	}

	brick_U = -1;
	colvel = 0.1;

	brickSp.x = 0;
	brickSp.y = 0;

	playerW = 100;
	playerH = 10;

	for (int i = 0; i < 20; i++) {
		brickCp[i].x = -1000;
		brickCp[i].y = -1000;
		brickCp[i].col = 2;
	}

	if (stageNum == 2)	brick_count = 14;
	if (stageNum == 1)	brick_count = 16;
}

//문자열 출력
void drawText(const char* text, int length, int x, int y, int num) {

	glRasterPos2f(x, y);
	if (num == 1) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, (int)text[i]);
		}
	}
	if (num == 3) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, (int)text[i]);
		}
	}
	if (num == 2) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, (int)text[i]);
		}
	}
	if (num == 4) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_8_BY_13, (int)text[i]);
		}
	}
	if (num == 5) {
		for (int i = 0; i < length; i++) {
			glutBitmapCharacter(GLUT_BITMAP_9_BY_15, (int)text[i]);
		}
	}
}

//플레이어 출력
void MD_Player() {
	glColor3f(0.35, 0.1, 0.0);
	glBegin(GL_POLYGON);
	glVertex2f(player.x - playerW / 2, player.y - playerH / 2);
	glVertex2f(player.x - playerW / 2, player.y + playerH / 2);
	glVertex2f(player.x + playerW / 2, player.y + playerH / 2);
	glVertex2f(player.x + playerW / 2, player.y - playerH / 2);
	glEnd();
}

//상하반전 플레이어 출력
void MD_Player_RE() {
	glColor3f(0.35, 0.1, 0.0);
	glBegin(GL_POLYGON);
	glVertex2f(player2.x - playerW / 2, player2.y - playerH / 2);
	glVertex2f(player2.x - playerW / 2, player2.y + playerH / 2);
	glVertex2f(player2.x + playerW / 2, player2.y + playerH / 2);
	glVertex2f(player2.x + playerW / 2, player2.y - playerH / 2);
	glEnd();
}

//공 그리기 
void Modeling_Circle(float radius, Point CC) {

	float	delta;
	delta = 2 * PI / polygon_num;

	glColor3f(0.0, 0.65, 0.0);
	glBegin(GL_POLYGON);
	for (int i = 0; i < polygon_num; i++)
		glVertex2f(CC.x + radius * cos(delta * i), CC.y + radius * sin(delta * i));
	glEnd();
}

//스테이지 2 벽돌 배치
void Stage2_Brick() {

	brickSp.x = width / 2 - 178;
	brickSp.y = height / 3 - 30;

	int x = 40;
	int y = 60;

	for (int i = 1; i <= 2; i++) {
		for (int j = 1; j <= 7; j++) {
			brickCp[(j - 1) + 7 * (i - 1)].x = brickSp.x + brickW / 2 + x * j;
			brickCp[(j - 1) + 7 * (i - 1)].y = brickSp.y + brickH / 2 + y * (i - 1) + 80;
		}
	}

	for (int i = 0; i <= brick_count - 1; i++) {
		if (brickCp[i].col) {
			glBegin(GL_POLYGON);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y - brickH / 2);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y + brickH / 2);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y + brickH / 2);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y - brickH / 2);
			glEnd();
		}
		if (brickCp[i].col <= 0) {
			brickCp[i].x = -100;
			brickCp[i].y = -100;
		}
	}
}

//스테이지 1 벽돌 배치
void Stage1_Brick() {

	brickSp.x = width / 2 - brickW / 2;
	brickSp.y = 250;

	int x = 40;
	int y = 60;

	brickCp[0].x = brickSp.x + brickW / 2;
	brickCp[0].y = brickSp.y + brickH / 2;
	brickCp[0].color = 2;

	for (int i = 1; i <= 3; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 2;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 1;
		if (i == 1) {
			brickCp[i].color = 1;
		}
	}

	for (int i = 4; i <= 8; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 6;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 2;
		if (i == 4) {
			brickCp[i].color = 2;
		}
		if (i == 7) {
			brickCp[i].color = 3;
		}
	}

	for (int i = 9; i <= 15; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 12;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 3;
		if (i == 10) {
			brickCp[i].color = 1;
		}
		if (i == 15) {
			brickCp[i].color = 3;
		}
	}

	for (int i = 0; i <= brick_count - 1; i++) {
		if (brickCp[i].color == 1) {
			glColor3f(1.0, 0.0, 0.0);
		}
		else if (brickCp[i].color == 2) {
			glColor3f(0.5, 0.5, 0.5);
		}
		else if (brickCp[i].color == 3) {
			glColor3f(0.9, 0.7, 0.1);
		}
		else {
			glColor3f(0.0, 0.0, 0.0);
		}
		if (brickCp[i].col) {
			glBegin(GL_POLYGON);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y - brickH / 2);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y + brickH / 2);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y + brickH / 2);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y - brickH / 2);
			glEnd();
		}
		if (brickCp[i].col == 0) {
			brickCp[i].x = -100;
			brickCp[i].y = -100;
		}
	}
}

//상하반전(ing)
void board_reflaction() {
	brickSp.x = width / 2 - brickW / 2;
	brickSp.y = -25;

	int x = 40;
	int y = 60;

	for (int i = 9; i <= 15; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 12;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 1;
		if (i == 10) {
			brickCp[i].color = 1;
		}
		if (i == 15) {
			brickCp[i].color = 3;
		}
	}
	for (int i = 4; i <= 8; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 6;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 2;
		if (i == 4) {
			brickCp[i].color = 2;
		}
		if (i == 7) {
			brickCp[i].color = 3;
		}
	}
	for (int i = 1; i <= 3; i++) {
		brickCp[i].x = brickSp.x + brickW / 2 + x * i - x * 2;
		brickCp[i].y = brickSp.y + brickH / 2 + y * 3;
		if (i == 1) {
			brickCp[i].color = 1;
		}
	}

	brickCp[0].x = brickSp.x + brickW / 2;
	brickCp[0].y = brickSp.y + brickH / 2 + y * 4;
	brickCp[0].color = 2;

	for (int i = 0; i <= brick_count - 1; i++) {
		if (brickCp[i].color == 1) {
			glColor3f(1.0, 0.0, 0.0);
		}
		else if (brickCp[i].color == 2) {
			glColor3f(0.5, 0.5, 0.5);
		}
		else if (brickCp[i].color == 3) {
			glColor3f(0.9, 0.7, 0.1);
		}
		else {
			glColor3f(0.0, 0.0, 0.0);
		}
		if (brickCp[i].col) {
			glBegin(GL_POLYGON);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y + brickH / 2);
			glVertex2f(brickCp[i].x + brickW / 2, brickCp[i].y - brickH / 2);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y - brickH / 2);
			glVertex2f(brickCp[i].x - brickW / 2, brickCp[i].y + brickH / 2);
			glEnd();
		}
		if (brickCp[i].col <= 0) {
			brickCp[i].x = -100;
			brickCp[i].y = -100;
		}
	}
}

//특정 벽돌 이벤트
void Col_item(int i) {
	if (stageNum == 1) {
		if (brickCp[i].color == 1) {
			refect *= -1;
			refectNum++;
			init();
		}
		if (brickCp[i].color == 2)	playerW -= 20;
		if (brickCp[i].color == 3)	playerW += 20;
	}
}

//벽돌 충돌
void Col_Brick(void) {

	float	disC, dis_lb, dis_lt, dis_rb, dis_rt;
	float	dis_lc, dis_rc, dis_tc, dis_bc;
	float	mr;
	mr = moving_ball_radius;

	for (int i = 0; i <= brick_count; i++) {

		disC = sqrt(pow((brickCp[i].x - moving_ball.x), 2) + pow((brickCp[i].y - moving_ball.y), 2));
		dis_lb = sqrt(pow((brickCp[i].x - brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y - brickH / 2 - moving_ball.y), 2));
		dis_lt = sqrt(pow((brickCp[i].x - brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y + brickH / 2 - moving_ball.y), 2));
		dis_rb = sqrt(pow((brickCp[i].x + brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y - brickH / 2 - moving_ball.y), 2));
		dis_rt = sqrt(pow((brickCp[i].x + brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y + brickH / 2 - moving_ball.y), 2));

		dis_lc = sqrt(pow((brickCp[i].x - brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y - moving_ball.y), 2));
		dis_rc = sqrt(pow((brickCp[i].x + brickW / 2 - moving_ball.x), 2) + pow((brickCp[i].y - moving_ball.y), 2));
		dis_tc = sqrt(pow((brickCp[i].x - moving_ball.x), 2) + pow((brickCp[i].y + brickH / 2 - moving_ball.y), 2));
		dis_bc = sqrt(pow((brickCp[i].x - moving_ball.x), 2) + pow((brickCp[i].y - brickH / 2 - moving_ball.y), 2));

		if (dis_lc <= mr || dis_rc <= mr || dis_bc <= mr || dis_tc <= mr) {

			if (brickCp[i].y - brickH / 2 <= moving_ball.y && brickCp[i].y + brickH / 2 >= moving_ball.y) {
				if (velocity.x > 0 && moving_ball.x + mr >= brickCp[i].x - brickW / 2) {
					brickCp[i].col = 0;
					brick_U++;
					velocity.x *= -1;
					Col_item(i);
					return;
				}
				if (velocity.x < 0 && brickCp[i].x + brickW / 2 >= moving_ball.x - mr) {
					brickCp[i].col = 0;
					brick_U++;
					velocity.x *= -1;
					Col_item(i);
					return;
				}
			}
			if (brickCp[i].x - brickW / 2 <= moving_ball.x && brickCp[i].x + brickW / 2 >= moving_ball.x) {
				if (velocity.y > 0 && moving_ball.y + mr >= brickCp[i].y - brickH / 2) {
					brickCp[i].col = 0;
					brick_U++;
					velocity.y *= -1;
					Col_item(i);
					return;
				}
				if (velocity.y < 0 && brickCp[i].y + brickH / 2 >= moving_ball.y - mr) {
					brickCp[i].col = 0;
					brick_U++;
					velocity.y *= -1;
					Col_item(i);
					return;
				}
			}
		}
		if (dis_lb <= mr) {
			brickCp[i].col = 0;
			brick_U++;
			velocity.x = -colvel;
			velocity.y = -colvel;
			Col_item(i);
			return;
		}
		if (dis_lt <= mr) {
			brickCp[i].col = 0;
			brick_U++;
			velocity.x = -colvel;
			velocity.y = colvel;
			Col_item(i);
			return;
		}
		if (dis_rb <= mr) {
			brickCp[i].col = 0;
			brick_U++;
			velocity.x = colvel;
			velocity.y = -colvel;
			Col_item(i);
			return;
		}
		if (dis_rt <= mr) {
			brickCp[i].col = 0;
			brick_U++;
			velocity.x = colvel;
			velocity.y = colvel;
			Col_item(i);
			return;
		}
	}
}

//플레이어 충돌
void Col_Player(Point player) {
	float	mr, lt, rt;
	lt = sqrt(pow((player.x - playerW / 2 - moving_ball.x), 2) + pow((player.y + playerH / 2 - moving_ball.y), 2));
	rt = sqrt(pow((player.x + playerW / 2 - moving_ball.x), 2) + pow((player.y + playerH / 2 - moving_ball.y), 2));

	mr = moving_ball_radius;

	if (lt <= mr) {
		velocity.x = -colvel;
		if (velocity.y > 0) {
			velocity.y *= -1;
		}
		else {
			velocity.y *= -1;
		}
		return;
	}
	if (rt <= mr) {
		velocity.x = colvel;
		if (velocity.y > 0) {
			velocity.y *= -1;
		}
		else {
			velocity.y *= -1;
		}
		return;
	}


	if ((moving_ball.y <= player.y + playerH / 2 + mr)) {
		if (moving_ball.x >= player.x - playerW / 2 && moving_ball.x <= player.x + playerW / 2) {
			if (moving_ball.x >= player.x - playerW / 2 && moving_ball.x <= player.x - playerW / 6) {
				velocity.x = -colvel;
			}
			if (moving_ball.x <= player.x + playerW / 2 && moving_ball.x >= player.x + playerW / 6) {
				velocity.x = colvel;
			}
			if (moving_ball.x > player.x - playerW / 12 && moving_ball.x < player.x + playerW / 12) {
				velocity.x = 0;
			}
			if (velocity.y > 0) {
				velocity.y *= -1;
			}
			else {
				velocity.y *= -1;
			}
		}
	}
}

//상하반전 플레이어 충돌
void Col_Player_RE(Point player) {

	float	mr, lb, rb;
	lb = sqrt(pow((player.x - playerW / 2 - moving_ball.x), 2) + pow((player.y - playerH / 2 - moving_ball.y), 2));
	rb = sqrt(pow((player.x + playerW / 2 - moving_ball.x), 2) + pow((player.y - playerH / 2 - moving_ball.y), 2));
	mr = moving_ball_radius;

	if (lb <= mr) {
		velocity.x = -colvel;
		if (velocity.y > 0) {
			velocity.y *= -1;
		}
		else {
			velocity.y *= -1;
		}
		return;
	}
	if (rb <= mr) {
		velocity.x = colvel;
		if (velocity.y > 0) {
			velocity.y *= -1;
		}
		else {
			velocity.y *= -1;
		}
		return;
	}
	if (moving_ball.y >= player.y - playerH / 2 - mr) {
		if (moving_ball.x >= player.x - playerW / 2 && moving_ball.x <= player.x + playerW / 2) {
			if (moving_ball.x >= player.x - playerW / 2 && moving_ball.x <= player.x - playerW / 6) {
				velocity.x = -colvel;
			}
			if (moving_ball.x <= player.x + playerW / 2 && moving_ball.x >= player.x + playerW / 6) {
				velocity.x = colvel;
			}
			if (moving_ball.x > player.x - playerW / 12 && moving_ball.x < player.x + playerW / 12) {
				velocity.x = 0;
			}
			if (velocity.y > 0) {
				velocity.y *= -1;
			}
			else {
				velocity.y *= -1;
			}
		}
	}
}

//성공 실패 화면 출력
void SuAFa(bool SF) {
	//글을 출력할 검은 배경색 그리기
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex2f(width / 6, height / 3);
	glVertex2f(width - width / 6, height / 3);
	glVertex2f(width - width / 6, height - height / 3);
	glVertex2f(width / 6, height - height / 3);
	glEnd();
	glColor3f(1.0, 1.0, 1.0);

	string t, t1;
	if (!SF) {
		t = "Game Over";
		t1 = "Press F5 to Retry Stage";
		drawText(t.data(), t.size(), width / 3 + 5, 260, 2);
		drawText(t1.data(), t1.size(), width / 5 + 5, 230, 2);
	}
	else {
		t = "Stage Clear";
		if (endx == 2) {
			t1 = "Press Enter to Game End";
			drawText(t.data(), t.size(), width / 3 + 5, 260, 2);
			drawText(t1.data(), t1.size(), width / 5, 230, 2);
		}
		if (endx == 1) {
			t1 = "Press Enter to Next Stage";
			drawText(t.data(), t.size(), width / 3 + 5, 260, 2);
			drawText(t1.data(), t1.size(), width / 5 - 3, 230, 2);
		}
	}
}

//윈도우창 충돌
void Collision_Walls(void) {

	if (bottom + moving_ball_radius >= moving_ball.y) {
		if (refect == 1)	velocity.y *= -1;
		else {
			velocity.x *= 0;
			velocity.y *= 0;
			SuAFa(false);
		}
	}
	if (bottom + height - moving_ball_radius <= moving_ball.y) {
		if (refect == 1 || stageNum == 2) {
			velocity.x *= 0;
			velocity.y *= 0;
			SuAFa(false);
		}
		else	velocity.y *= -1;
	}
	if (left + moving_ball_radius >= moving_ball.x) 	velocity.x *= -1;
	if (left + width - moving_ball_radius <= moving_ball.x)		velocity.x *= -1;
}

//시작, 끝 화면 출력
void Home_End() {

	if (homex == 0 || endx == 3) {
		glClearColor(0.85, 0.4, 0.1, 0.0);
		glClear(GL_COLOR_BUFFER_BIT);

		glLineWidth(3.0);

		for (int i = 0; i < 6; i++) {
			glBegin(GL_LINES);
			glColor3f(1.0, 1.0, 1.0);
			glVertex2f(0, i * 87);
			glVertex2f(width + helpSz, i * 87);
			glEnd();
		}

		for (int j = 0; j < 6; j++) {
			int i = 0;
			if (j % 2 == 1) {
				i = 1;
			}
			for (i; i < 6; i += 2) {
				glBegin(GL_LINES);
				glColor3f(1.0, 1.0, 1.0);
				glVertex2f(i * 130 + 30, j * 87);
				glVertex2f(i * 130 + 30, (j + 1) * 87);
				glEnd();
			}
		}
		string Title, t1;
		int b = 0;

		if (stageClear[0] == 1 && stageClear[1] == 1 && endx == 3) {
			homex = 2;
			Title = "The End";
			t1 = "Press Enter to Game ReStart";
			b = 3;
		}
		if (homex == 0) {
			Title = "Breakout";
			t1 = "Press Enter to Game Start";
		}

		drawText(Title.data(), Title.size(), (width + helpSz) / 2 - 50, 300, 2);
		if (a % 1000 >= 0 && a % 1000 <= 650) {
			drawText(t1.data(), t1.size(), (width + helpSz) / 2 - 70 - b, 130, 3);
		}
	}
}

//도움말
void help() {
	if (homex == 1) {
		//도움말 배경색
		glColor3f(0.7, 0.7, 0.7);
		glBegin(GL_POLYGON);
		glVertex2f(width, 0);
		glVertex2f(width, height);
		glVertex2f(width + helpSz, height);
		glVertex2f(width + helpSz, 0);
		glEnd();

		//도움말, 게임 구분하기 위한 선
		glLineWidth(3.0);

		glBegin(GL_LINES);
		glColor3f(0.0, 0.0, 0.0);
		glVertex2f(width, 0);
		glVertex2f(width, height);
		glEnd();

		glBegin(GL_LINES);
		glColor3f(0.0, 0.0, 0.0);
		glVertex2f(width, height - 90);
		glVertex2f(width + helpSz, height - 90);
		glEnd();

		string text, t1, t2, t3, t4, t5, stage;
		string item1, tt1, tt2;
		text = "HELP";
		t1 = "Start : Space Bar";
		t2 = "Retry Stage : F5";
		t3 = "Ball Speed : " + to_string(int(round(colvel * 100)));
		t4 = "Ball SpeedUp : Q";

		drawText(text.data(), text.size(), width + helpSz / 3 + 10, 450, 1);
		drawText(t1.data(), t1.size(), width + 10, 350, 5);
		drawText(t2.data(), t2.size(), width + 10, 320, 5);
		drawText(t3.data(), t3.size(), width + 10, 290, 5);
		drawText(t4.data(), t4.size(), width + 10, 260, 5);

		tt1 = "Plaver Move : <- or ->";
		tt2 = "Reverse Move : A or D";

		drawText(tt1.data(), tt1.size(), width + 10, 70, 5);
		drawText(tt2.data(), tt2.size(), width + 10, 40, 5);

		for (int i = 0; i < 3; i++) {
			if (i == 0) {
				glColor3f(1.0, 0.0, 0.0);
				item1 = "Upside Down";
			}
			if (i == 1) {
				glColor3f(0.9, 0.7, 0.1);
				item1 = "Player lengthened";
			}
			if (i == 2) {
				glColor3f(0.5, 0.5, 0.5);
				item1 = "Player shortened";
			}

			glBegin(GL_POLYGON);
			glVertex2f(width + 30 - brickW / 2, 220 - i * 50 - brickH / 2);
			glVertex2f(width + 30 - brickW / 2, 220 - i * 50 + brickH / 2);
			glVertex2f(width + 30 + brickW / 2, 220 - i * 50 + brickH / 2);
			glVertex2f(width + 30 + brickW / 2, 220 - i * 50 - brickH / 2);
			glEnd();
			glColor3f(0.0, 0.0, 0.0);

			drawText(item1.data(), item1.size(), width + 57, 215 - i * 50, 5);
		}
	}
}

//스테이지
void stage(void) {

	if (homex == 1) {
		if (brick_U >= brick_count - 1) {
			if (stageNum == 1) {
				stageClear[0] = 1;
				endx++;
			}
			if (stageNum == 2) {
				stageClear[1] = 1;
				endx++;
			}
			init();
		}
		if (stageNum == 1) {
			if (stageClear[0] == 0) {
				glClearColor(0.70, 0.85, 1.0, 0.0);
				glClear(GL_COLOR_BUFFER_BIT);
			}
			else	SuAFa(true);
		}
		if (stageNum == 2) {
			if (stageClear[1] == 0) {
				glClearColor(0.70, 0.85, 1.0, 0.0);
				glClear(GL_COLOR_BUFFER_BIT);
			}
			else 	SuAFa(true);
		}
	}
}

void RenderScene(void) {
	if (homex == 0 || endx == 3) {
		a++;
		Home_End();
	}
	else {
		glClearColor(0.70, 0.85, 1.0, 0.0);
		glClear(GL_COLOR_BUFFER_BIT);

		stage();

		if (refect == 1) {
			board_reflaction();
			MD_Player_RE();
			Col_Player_RE(player2);
		}
		else {
			if (stageNum == 1 && stageClear[0] == 0) {
				Stage1_Brick();
			}
			if (stageNum == 2 && stageClear[1] == 0) {
				Stage2_Brick();
			}
			MD_Player();
			Col_Player(player);
			if (stageNum == 2) {
				MD_Player_RE();
				Col_Player_RE(player2);
			}
		}

		Col_Brick();
		Collision_Walls();

		moving_ball.x += velocity.x;
		moving_ball.y += velocity.y;

		Modeling_Circle(moving_ball_radius, moving_ball);
		help();
	}
	glutSwapBuffers();
	glFlush();
}

//키보드 조작
void player_key(int key, int x, int y) {

	switch (key) {
	case GLUT_KEY_F5:
		refect = -1;
		refectNum = 0;
		init();
		break;
	case GLUT_KEY_LEFT:
		if (player.x <= playerW / 2) {
			break;
		}
		if (refect == -1) {
			if (start == 1) {
				moving_ball.x -= playX;
				player.x -= playX;
				break;
			}
			player.x -= playX;
		}
		break;
	case GLUT_KEY_RIGHT:
		if (player.x >= width - playerW / 2) {
			break;
		}
		if (refect == -1) {
			if (start == 1) {
				moving_ball.x += playX;
				player.x += playX;
				break;
			}
			player.x += playX;
		}
		break;
	}
}
//키보드 조작
void game_key(unsigned char key, int x, int y) {

	switch (key) {

	case 13:
		if (stageNum == 1 && endx == 1) {
			stageNum = 2;
			init();
			break;
		}
		if (stageNum == 2 && endx == 2) {
			endx = 3;
			break;
		}
		if (endx == 3) {
			homex = 0;
			endx = 0;
			stageClear[0] = 0;
			stageClear[1] = 0;
			stageNum = 1;
			init();
			break;
		}
		else homex = 1;
		break;
	case 32:
		if (start == 0 || homex == 0)	break;
		moving_ball.y += 2;
		velocity.y = colvel;
		player.y -= 1;
		start = 0;
		break;
	case 'q':
		if (start == 1 && homex == 1 && refect == -1) {
			if (colvel >= 1.48) 	break;
			velocity.x += 0.02;
			velocity.y += 0.02;
			colvel += 0.02;
		}
		break;
	case 'Q':
		if (start == 1 && homex == 1 && refect == -1) {
			if (colvel >= 1.48)		break;

			velocity.x += 0.02;
			velocity.y += 0.02;
			colvel += 0.02;
		}
		break;
	case 'a':
		if (player2.x <= playerW / 2)	break;
		if (start == 1) {
			player2.x -= playX;
			if (refect == 1) {
				moving_ball.x -= playX;
			}
			break;
		}
		player2.x -= playX;
		break;
	case 'A':
		if (player2.x <= playerW / 2)	break;
		if (start == 1) {
			player2.x -= playX;
			if (refect == 1) {
				moving_ball.x -= playX;
			}
			break;
		}
		player2.x -= playX;
		break;
	case 'd':
		if (player2.x >= width - playerW / 2)	break;
		if (start == 1) {
			player2.x += playX;
			if (refect == 1) {
				moving_ball.x += playX;
			}
			break;
		}
		player2.x += playX;
		break;
	case 'D':
		if (player2.x >= width - playerW / 2)	break;
		if (start == 1) {
			player2.x += playX;
			if (refect == 1) {
				moving_ball.x += playX;
			}
			break;
		}
		player2.x += playX;
		break;
	}
}

void main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitWindowPosition(100, 100);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowSize(width + helpSz, height);
	glutCreateWindow("Brick");
	init();
	glutReshapeFunc(MyReshape);
	glutDisplayFunc(RenderScene);
	glutIdleFunc(RenderScene);
	glutSpecialFunc(player_key);
	glutKeyboardFunc(game_key);
	glutMainLoop();
}