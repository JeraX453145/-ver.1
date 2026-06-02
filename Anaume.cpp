#include<iostream>
#include<windows.h>
#include<cstdlib>
#include<ctime>

int main() {

	//起動するたびに一番下の穴の位置をランダムで変更する

	srand(time(NULL));
   
	//落ちてくるブロックの座標
	int blockX = 10;
	int blockY = 0;

    //下にあるターゲットの設定
	int targetY = 15;
	int stageWidth = 20;
	int holeX = rand() % (stageWidth - 1);
    
	
	//自動落下のスピード調整

	int fallCounter = 0;
	int fallSpeed = 5;

	// メインループ
	while (true) {
		system("cls");

		//計算

		fallCounter++;
		if (fallCounter >= fallSpeed) {
			blockY++;
			fallCounter = 0;
		}

		//ブロックの左右移動

		if (GetAsyncKeyState(VK_LEFT) && blockX > 0) {
			blockX--;
		}
		   

		if (GetAsyncKeyState(VK_RIGHT) && blockX < stageWidth -1) {
			blockX++;
		}

		//壁を突き抜けないようにさせる

		if (blockY >= targetY) {
			blockY = targetY;

			if (blockX == holeX) {
				system("cls");
				std::cout << "================================" << std::endl;
				std::cout << "        GAME CLEAR !!!!!!!      " << std::endl;
				std::cout << "================================" << std::endl;
				std::cout << "=======  YOU WIN THE GAME ======" << std::endl;
				std::cout << "/n 【スペースキーを押してもう一回！】" << std::endl;

				Sleep(500);

				while (true) {
					if (GetAsyncKeyState(VK_SPACE)) {
						blockX = 10;
						blockY = 0;
						fallCounter = 0;
						holeX = rand() % (stageWidth - 1);
						break;
					}
					Sleep(10);
				}

			} else {
				system("cls");
				std::cout << "================================" << std::endl;
				std::cout << "           GAME OVER ...        " << std::endl;
				std::cout << "================================" << std::endl;
				std::cout << "======= YOU MIS THE GAME =======" << std::endl;
				std::cout << "/n 【スペースキーを押してもう一回！】" << std::endl;

				Sleep(500);

				while (true) {
					if (GetAsyncKeyState(VK_SPACE)) {
						blockX = 10;
						blockY = 0;
						fallCounter = 0;
						holeX = rand() % (stageWidth - 1);
						break;
					}
				}
			}

		}

		//描画

		//ブロックの高さ
		for (int i = 0; i < blockY; i++) {
			std::cout <<  std::endl;
		}

		//ブロックの横位置
		for (int i = 0; i < blockX;i++) {
			std::cout << " ";
		}
		std::cout << "□" << std::endl;


		//ブロックの隙間
		int gap = targetY - blockY - 1;
		if (gap < 0)gap = 0;

		for (int i = 0; i < gap; i++) {
			std::cout << std::endl;
		}\
		
		//穴あき壁の表示
		for (int i = 0; i < stageWidth; i++) {
			if (i == holeX) {
				std::cout << " ";
			} else {
				std::cout << "■";
			}
		}
		std::cout << std::endl;

		//フレーム
		Sleep(10);
	}

	return 0;
}