#include "raylib.h"
#include <cmath>
#include <vector>
#include <utility>

enum Screen { MENU, DIFFICULTY, PROBLEM_LIST, PUZZLE };

const int SIZE = 9;
const int START_X = 70;
const int START_Y = 80;
const int GAP = 50;

using Stone = std::pair<int, int>; // {row, col}

struct Move {
	int row;
	int col;
	int color; // 1: 흑, 2: 백
	std::vector<Stone> capturedStones;
};

struct Problem {
	std::vector<Stone> blackStones;
	std::vector<Stone> whiteStones;
	std::vector<Move> solution;
	std::vector<std::vector<Move>> wrongSolutions;
};


const std::vector<Problem> hardProblems = {

	// Hard 1
	{
		// 흑돌
		{
			{4,1},
			{5,2},
			{6,2},
			{7,2},{7,3}
		},

	// 백돌
	{
		{3,0},{3,1},{3,2},
		{4,2},
		{5,3},
		{6,3},{6,4},
		{7,4},{7,5}
	},

	// 정답 수순
	{
		{5,1,1,{}},
		{6,0,2,{}},
		{8,1,1,{}}
	},

	// 실패 수순 전체
	{
		// 실패 수순 1
		{
			{5,0,1,{}},
			{5,1,2,{}},
			{6,1,1,{{5,1}}},
			{7,0,2,{}}
		},

	// 실패 수순 2
	{
		{7,0,1,{}},
		{8,1,2,{}},
		{5,0,1,{}},
		{4,0,2,{}},
		{5,1,1,{}},
		{8,3,2,{}},
		{8,2,1,{}},
		{7,1,2,{}}
	},

	// 실패 수순 3
	{
		{5,1,1,{}},
		{6,0,2,{}},
		{7,0,1,{}},
		{7,1,2,{}},
		{6,1,1,{}},
		{8,0,2,{{7,0}}}
	}
}
}, // Hard 1 종료


// Hard 2
{
	// 흑돌
	{
		{0,6},
		{1,6},
		{2,0},{2,1},{2,6},
		{3,1},{3,2},{3,3},{3,4},{3,5}
	},

	// 백돌
	{
		{0,1},
		{1,0},{1,1},{1,2},{1,5},
		{2,4},{2,5}
	},

	// 정답 수순 (임시)
	{
		{1,3,1,{}},
		{2,3,2,{}},
		{0,3,1,{}},
		{0,4,2,{}},
		{2,2,1,{}}
	},

	// 실패 수순

	{
		{
			{0,5,1,{}},
			{0,3,2,{}}
		},

		{
			{2,3,1,{}},
			{1,3,2,{}}
		},

		{
			{0,3,1,{}},
			{1,3,2,{}},
			{0,5,1,{}},
			{0,4,2,{}}
		},

		{
			{0,4,1,{}},
			{0,3,2,{}},
			{1,3,1,{}},
			{2,3,2,{}},
			{0,2,1,{{0,3}}},
			{1,4,2,{}}
		},

		{
			{1,3,1,{}},
			{2,3,2,{}},
			{0,4,1,{}},
			{0,3,2,{}}
		},

 }

}, // Hard 2 종료

// Hard 3
{
	// 흑돌
	{
		{ 1, 5 }, { 1,7 },
		{ 2,5 },
		{ 3,2 }, { 3,5 },
		{ 4,1 }, { 4,5 },
		{ 5,1 }, { 5,2 }, { 5,3 }, { 5,4 }, { 5,5 }
	},

	// 백돌
{
	{1,3},{1,4},
	{2,1},{2,4},
	{3,4},
	{4,2},{4,3},{4,4}
},

// 정답 수순
{
	{2,2,1,{}},
	{1,2,2,{}},
	{2,0,1,{}},
	{1,0,2,{}},
	{0,1,1,{}},
	{1,1,2,{}},
	{3,1,1,{}}
},

// 실패 수순
{
	{
		{3,1,1,{}},
		{2,2,2,{}}
	},

	 {
		{2,2,1,{}},
		{1,2,2,{}},
		{2,0,1,{}},
		{1,0,2,{}},
		{3,1,1,{}},
		{0,1,2,{}}
	 }
}

}


}; // hardProblems 종료

const std::vector<Problem> midProblems = {

	// Medium 1
	// Medium 1
	{
		// 흑돌
		{
			{0,5},
			{1,2},{1,5},
			{2,2},{2,3},{2,4},
			{3,5},{3,6},{3,8},
			{4,7},{4,8},
			{5,6}
		},

	// 백돌
	{
		{1,3},{1,4},{1,6},{1,7},
		{2,5},{2,6},{2,7},{2,8},
		{3,7}
	},

	// 정답 수순 (추가 예정)
	// 정답 수순 (임시 테스트용)
	{
		{1,8,1,{}},
		{0, 8, 2,{{1,8}}},
		{0,6,1,{}}
	},
	// 실패 수순
 {
	 {
		 {0,3,1,{}},
		 {0,6,2,{}}
	 },

	 {
		 {0,4,1,{}},
		 {0,6,2,{}}
	 },

	 {
		 {0,6,1,{}},
		 {0,7,2,{}}
	 },

	 {
		 {0,7,1,{}},
		 {0,8,2,{}}
	 }
 }
 },

	// Medium 2
	{
		// 흑돌
		{
			{0,3},
			{1,3},
			{2,0},{2,3},
			{3,1},{3,2},{3,3}
		},

	// 백돌
	{
		{0,4},
		{1,1},{1,4},
		{2,4},
		{3,0},{3,4},
		{4,0},{4,1},{4,2},{4,3},{4,4}
	},

	// 정답 수순
{
	{2,1,1,{}},  // 흑 1
	{1,2,2,{}},  // 백 2
	{0,2,1,{}},  // 흑 3
	{0,1,2,{}},  // 백 4
	{1,0,1,{}}   // 흑 5
},


// 실패 수순
{
	{
		{0,1,1,{}},
		{2,1,2,{}},
	},

	{
		{1,0,1,{}},
		{2,1,2,{}},
	},

	{
		{1,2,1,{}},
		{2,1,2,{}},
	},

	{
		{2,1,1,{}},  // 흑 1
		{1,2,2,{}},  // 백 2
		{1,0,1,{}},
		{0,2,2,{}},
		{0,1,1,{}},
		{0,0,2,{{0,1}}}
	},

	{
		{2,1,1,{}},  // 흑 1
		{1,2,2,{}},  // 백 2
		{0,1,1,{}},
		{0,2,2,{}},
		{1,0,1,{}},
		{0,0,2,{{0,1}}}
	},

}
},


// Medium 3: 먹여치기로 옥집 만들기
{
	// 흑돌
	{
		{4,1},{4,3},{4,4},{4,5},{4,6},
		{5,2},{5,7},
		{6,1},{6,4},{6,6},{6,7},
		{7,1},{7,7},
		{8,3},{8,7}
	},

	// 백돌
	{
		{5,3},{5,4},{5,5},{5,6},
		{6,2},{6,3},{6,5},
		{7,2},{7,6},
		{8,1},{8,4},{8,5}
	},

	// 정답 수순
	{
		{8,2,1,{}},              // 흑 1: 먹여치기
		{7,3,2,{{8,2},{8,3}}},  // 백 2: 흑돌 두 점 따냄
		{8,2,1,{}},              // 흑 3: 눈 모양 방해
		{8,6,2,{}},              // 백 4: 대응
		{7,4,1,{}}               // 흑 5: 백의 눈 확보 방해
	},


	// 실패 수순
	{
		{
			{7,4,1,{}},
			{7,3,2,{}}
		},

		{
			{7,5,1,{}},
			{7,3,2,{}}
		},

		{
			{8,6,1,{}},
			{7,3,2,{}}
		},

		{
			 {8,2,1,{}},              // 흑 1: 먹여치기
			 {7,3,2,{{8,2},{8,3}}},  // 백 2: 흑돌 두 점 따냄
			 {7,4,1,{}},
			 {8,2,2,{}}
		}
	}
},


// Medium 4: 흑선흑활 (정답 수순 미완성)
{
	{{5,5},{5,6},{5,7},{6,3},{6,4},{6,5},{6,7},{7,3},{8,7}},
	{{4,5},{4,6},{4,7},{4,8},{5,2},{5,3},{5,4},{5,8},
	{6,2},{6,8},{7,0},{7,2},{7,7},{8,8}},

	{
		{7,6,1,{}},
		{8,6,2,{{8,7}}},
		{7,5,1,{}},
		{8,4,2,{}},
		{8,3,1,{}},
		{8,5,2,{}},
		{7,4,1,{}}
	}, // 정답 확정 후 등록

	// 실패 수순
 {
	 {
		{7,6,1,{}},
		{8,6,2,{{8,7}}},
		{8,5,1,{}},
		{8,4,2,{}}
	 },

 }
}
}; // midProblems 종료

// 문제 데이터
const std::vector<Problem> easyProblems = {
	// Easy Problem 1: 단수
	{
		{{3, 4}, {3, 5}, {4, 3}, {5, 4}, {5, 5}},
		{{4, 4}, {4, 5}},
		{
			{4, 6, 1, {{4, 4}, {4, 5}}}
		},

		{
			{{0,0,1,{}},{4,6,2,{}}}
		}

	},

	// Easy Problem 2: 환격
	{
		{{3, 4}, {3, 5}, {4, 3}, {4, 6}, {5, 6}, {6, 5}},
		{{4, 4}, {4, 5}, {5, 3}, {6, 4}},
		{
			{5, 4, 1, {}},
			{5, 5, 2, {{5, 4}}},
			{5, 4, 1, {{4, 4}, {4, 5}, {5, 5}}}
		}

	},
	// Easy Problem 3: 장문
	{

		{{3,4},{3,5},{4,3},{5,3},{6,4},{4,6}},
		{{4,4},{4,5},{5,4},{5,5},{7,6}},
		{
			{6,6,1,{}},
			{5,6,2,{}},
			{5,7,1,{}},
			{6,5,2,{}},
			{7,5,1,{{4,4},{4,5},{5,4},{5,5},{5,6},{6,5}}}}

	},

	// Easy Problem 4: 축 연습
	{
		// 초기 흑돌
		{{4,3}, {3,4}, {5,4}, {5,5}},

		// 초기 백돌
		{{4,4}, {4,5}},

		// 정답 수순
		{
			{4,6,1,{}},  // 흑 1
			{3,5,2,{}},  // 백 2
			{2,5,1,{}},  // 흑 3
			{3,6,2,{}},  // 백 4
			{3,7,1,{}},  // 흑 5
			{2,6,2,{}},  // 백 6
			{1,6,1,{}},  // 흑 7
		}

	},

	// Easy Problem 5: 촉촉수
{
	// 흑돌
	{
		{1,2}, {1,3},
		{2,1}, {3,1},
		{4,1}, {4,4},
		{5,2}, {5,3}
	},

	// 백돌
	{
		{2,2}, {2,3},
		{3,2}, {3,4},
		{4,2}, {4,3}
	},

	// 정답 수순 (추가 예정)
	{
		{2,4,1,{}},
		{3,3,2,{}},
		{3,5,1,{{2,2},{2,3},{3,2},{3,3},{4,3},{4,2},{3,4}}}
	}

	}

};



// 현재 난이도에 맞는 문제 목록 반환
const std::vector<Problem>& getProblems(int level) {
	if (level == 1) return easyProblems;
	if (level == 2) return midProblems;
	return hardProblems;
}

// 난이도별 문제 버튼 개수
int getProblemCount(int level) {
	int slots;

	if (level == 1) slots = 5;
	else if (level == 2) slots = 4;
	else slots = 3;

	return slots;
}

// 난이도 이름 반환
const char* getLevelName(int level) {
	if (level == 1) return "Easy";
	if (level == 2) return "Medium";
	return "Hard";
}

// 문제 버튼의 위치와 크기 반환
Rectangle getProblemButton(int index) {
	int col = index % 2;
	int row = index / 2;

	return Rectangle{
		85.0f + col * 250.0f,
		145.0f + row * 70.0f,
		230.0f,
		56.0f
	};
}

// 문제 초기 돌 배치
void loadProblem(const Problem& problem, int board[SIZE][SIZE]) {

	// 바둑판 초기화
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {
			board[r][c] = 0;
		}
	}

	// 흑돌 배치
	for (const Stone& stone : problem.blackStones) {
		board[stone.first][stone.second] = 1;
	}

	// 백돌 배치
	for (const Stone& stone : problem.whiteStones) {
		board[stone.first][stone.second] = 2;
	}
}

// 정해진 수순에 따라 착수 및 사석 제거
void playMove(int board[SIZE][SIZE], const Move& move) {

	board[move.row][move.col] = move.color;

	for (const Stone& stone : move.capturedStones) {
		board[stone.first][stone.second] = 0;
	}
}

// 버튼 그리기
void drawButton(Rectangle button, const char* label, Color color) {

	DrawRectangleRec(button, color);

	const int fontSize = 22;
	int textWidth = MeasureText(label, fontSize);

	int x = (int)(button.x + (button.width - textWidth) / 2);
	int y = (int)(button.y + (button.height - fontSize) / 2);

	DrawText(label, x, y, fontSize, WHITE);
}

// 바둑판 그리기
void drawBoard(const int board[SIZE][SIZE]) {

	DrawRectangle(45, 55, 450, 450, Color{ 215,172,100,255 });

	// 바둑판 선
	for (int i = 0; i < SIZE; i++) {
		int p = i * GAP;

		DrawLine(START_X + p, START_Y,
			START_X + p, START_Y + 8 * GAP, BLACK);

		DrawLine(START_X, START_Y + p,
			START_X + 8 * GAP, START_Y + p, BLACK);
	}

	// 바둑돌
	for (int r = 0; r < SIZE; r++) {
		for (int c = 0; c < SIZE; c++) {

			int x = START_X + c * GAP;
			int y = START_Y + r * GAP;

			if (board[r][c] == 1) {
				DrawCircle(x, y, 21, BLACK);
			}
			else if (board[r][c] == 2) {
				DrawCircle(x, y, 21, WHITE);
				DrawCircleLines(x, y, 21, BLACK);
			}
		}
	}
}

int main() {

	InitWindow(650, 570, "Baduk Tsumego");
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);

	Screen screen = MENU;
	bool quit = false;

	int level = 0;
	int problemNumber = 0;
	int step = 0;

	int board[SIZE][SIZE] = {};

	bool solved = false;
	bool wrong = false;
	bool pendingWrong = false;
	int wrongIndex = -1;
	double wrongTime = 0.0;

	// 백의 자동 착수 대기
	bool waitingForWhite = false;
	double whiteMoveTime = 0.0;

	Rectangle solveBtn = { 175,240,300,60 };
	Rectangle exitBtn = { 175,330,300,60 };

	Rectangle easyBtn = { 175,180,300,60 };
	Rectangle mediumBtn = { 175,270,300,60 };
	Rectangle hardBtn = { 175,360,300,60 };

	while (!WindowShouldClose() && !quit) {

		// ESC: 이전 화면
		if (IsKeyPressed(KEY_ESCAPE)) {

			if (screen == PUZZLE) {
				screen = PROBLEM_LIST;
				waitingForWhite = false;
			}
			else if (screen == PROBLEM_LIST) {
				screen = DIFFICULTY;
			}
			else if (screen == DIFFICULTY) {
				screen = MENU;
			}
		}

		// R: 현재 문제 초기화
		if (screen == PUZZLE &&
			IsKeyPressed(KEY_R) &&
			problemNumber >= 1 &&
			problemNumber <= (int)getProblems(level).size()) {

			const Problem& problem =
				getProblems(level)[problemNumber - 1];

			loadProblem(problem, board);

			step = 0;
			solved = false;
			wrong = false;
			pendingWrong = false;
			wrongIndex = -1;
			waitingForWhite = false;
		}

		// 마우스 클릭
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {

			Vector2 mouse = GetMousePosition();

			// 시작 화면
			if (screen == MENU) {

				if (CheckCollisionPointRec(mouse, solveBtn)) {
					screen = DIFFICULTY;
				}
				else if (CheckCollisionPointRec(mouse, exitBtn)) {
					quit = true;
				}
			}

			// 난이도 선택
			else if (screen == DIFFICULTY) {

				if (CheckCollisionPointRec(mouse, easyBtn)) {
					level = 1;
					screen = PROBLEM_LIST;
				}
				else if (CheckCollisionPointRec(mouse, mediumBtn)) {
					level = 2;
					screen = PROBLEM_LIST;
				}
				else if (CheckCollisionPointRec(mouse, hardBtn)) {
					level = 3;
					screen = PROBLEM_LIST;
				}
			}

			// 문제 목록
			else if (screen == PROBLEM_LIST) {

				int count = getProblemCount(level);

				const std::vector<Problem>& problems =
					getProblems(level);

				for (int i = 0; i < count; i++) {

					Rectangle button = getProblemButton(i);

					if (CheckCollisionPointRec(mouse, button)) {

						// 등록된 문제만 실행
						if (i < (int)problems.size() &&
							!problems[i].solution.empty()) {

							problemNumber = i + 1;
							loadProblem(problems[i], board);

							step = 0;
							solved = false;
							wrong = false;
							pendingWrong = false;
							wrongIndex = -1;
							waitingForWhite = false;

							screen = PUZZLE;
						}

						break;
					}
				}
			}

			// 문제 풀이
			else if (screen == PUZZLE &&
				!solved && !wrong && !pendingWrong &&
				!waitingForWhite &&
				problemNumber >= 1 &&
				problemNumber <= (int)getProblems(level).size()) {

				const Problem& problem =
					getProblems(level)[problemNumber - 1];

				int col = (int)std::round((mouse.x - START_X) / GAP);
				int row = (int)std::round((mouse.y - START_Y) / GAP);

				if (row >= 0 && row < SIZE && col >= 0 && col < SIZE &&
					std::abs(mouse.x - (START_X + col * GAP)) < 18 &&
					std::abs(mouse.y - (START_Y + row * GAP)) < 18 &&
					board[row][col] == 0) {

					// 실패 수순은 처음부터의 전체 수순으로 등록한다.
					const auto& line = wrongIndex < 0 ? problem.solution
						: problem.wrongSolutions[wrongIndex];
					auto matches = [&](const Move& m) {
						return m.row == row && m.col == col && m.color == 1;
						};
					if (step < (int)line.size() && matches(line[step])) {
						playMove(board, line[step++]);
					}
					else {
						int branch = -1;
						if (wrongIndex < 0) {
							for (int i = 0; i < (int)problem.wrongSolutions.size(); i++) {
								const auto& candidate = problem.wrongSolutions[i];
								if (step >= (int)candidate.size() || !matches(candidate[step])) continue;
								bool samePrefix = true;
								for (int j = 0; j < step; j++) {
									const Move& a = candidate[j];
									const Move& b = problem.solution[j];
									if (a.row != b.row || a.col != b.col || a.color != b.color ||
										a.capturedStones != b.capturedStones) samePrefix = false;
								}
								if (samePrefix) { branch = i; break; }
							}
						}
						if (branch >= 0) {
							wrongIndex = branch;
							playMove(board, problem.wrongSolutions[branch][step++]);
						}
						else {
							// 미등록 오답: 돌을 표시하고 1초 뒤 실패 처리
							board[row][col] = 1;
							pendingWrong = true;
							wrongTime = GetTime();
						}
					}
					if (!pendingWrong) {
						const auto& active = wrongIndex < 0 ? problem.solution
							: problem.wrongSolutions[wrongIndex];
						if (step == (int)active.size()) {
							if (wrongIndex < 0) solved = true;
							else wrong = true;
						}
						else if (active[step].color == 2) {
							waitingForWhite = true;
							whiteMoveTime = GetTime();
						}
					}
				}
			}
		}

		if (screen == PUZZLE && pendingWrong && GetTime() - wrongTime >= 1.0) {
			pendingWrong = false;
			wrong = true;
		}

		// 1초 후 백 자동 착수 (정답 / 실패 수순 공통)
		if (screen == PUZZLE && waitingForWhite && GetTime() - whiteMoveTime >= 1.0) {
			const Problem& problem = getProblems(level)[problemNumber - 1];
			const auto& active = wrongIndex < 0 ? problem.solution
				: problem.wrongSolutions[wrongIndex];
			if (step < (int)active.size() && active[step].color == 2) {
				playMove(board, active[step++]);
			}
			if (step == (int)active.size()) {
				solved = wrongIndex < 0;
				wrong = wrongIndex >= 0;
				waitingForWhite = false;
			}
			else if (active[step].color == 2) {
				whiteMoveTime = GetTime();
			}
			else {
				waitingForWhite = false;
			}
		}

		// 화면 출력
		BeginDrawing();
		ClearBackground(RAYWHITE);

		// 시작 화면
		if (screen == MENU) {

			DrawText("BADUK TSUMEGO", 175, 110, 32, DARKGRAY);

			drawButton(solveBtn, "Solve Problems", DARKBROWN);
			drawButton(exitBtn, "Exit", GRAY);
		}

		// 난이도 선택
		else if (screen == DIFFICULTY) {

			DrawText("Select Difficulty", 180, 90, 32, DARKGRAY);

			drawButton(easyBtn, "Easy", DARKGREEN);
			drawButton(mediumBtn, "Medium", BROWN);
			drawButton(hardBtn, "Hard", MAROON);

			DrawText("ESC: Back", 260, 480, 18, GRAY);
		}

		// 문제 목록
		else if (screen == PROBLEM_LIST) {

			DrawText(
				TextFormat("%s Problems", getLevelName(level)),
				190, 60, 32, DARKGRAY
			);

			int count = getProblemCount(level);

			const std::vector<Problem>& problems =
				getProblems(level);

			for (int i = 0; i < count; i++) {

				Rectangle button = getProblemButton(i);

				bool available =
					(i < (int)problems.size() &&
						!problems[i].solution.empty());

				drawButton(
					button,
					TextFormat("Problem %d", i + 1),
					available ? DARKGREEN : GRAY
				);
			}

			DrawText("Green: Playable   Gray: Coming soon",
				145, 504, 18, DARKGRAY);

			DrawText("ESC: Back", 260, 535, 18, GRAY);
		}

		// 문제 풀이 화면
		else if (screen == PUZZLE) {

			DrawText(
				TextFormat("%s - Problem %d",
					getLevelName(level), problemNumber),
				70, 20, 28, DARKGRAY
			);

			drawBoard(board);

			if (solved) {
				DrawText("Solved!", 510, 100, 16, DARKGRAY);
			}
			else if (wrong) {
				DrawText("Failed", 510, 100, 16, DARKGRAY);
			}
			else if (pendingWrong) {
				DrawText("Checking...", 510, 100, 16, DARKGRAY);
			}
			else if (waitingForWhite) {
				DrawText("White thinking...", 510, 100, 16, DARKGRAY);
			}
			else {
				DrawText("Black to play", 510, 100, 16, DARKGRAY);
			}

			DrawText("Follow the sequence",
				510, 130, 13, DARKGRAY);

			if (solved) {
				DrawText("Correct!", 510, 190, 20, DARKGREEN);
			}
			else if (wrong) {
				DrawText("Try again!", 510, 190, 18, MAROON);
			}

			DrawText("R: Retry", 510, 465, 17, GRAY);
			DrawText("ESC: Back", 510, 495, 17, GRAY);
		}

		EndDrawing();
	}

	CloseWindow();
	return 0;
}
