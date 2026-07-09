#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vector.h"

#ifdef USE_IMGUI
#include <imgui.h>
#endif



const char kWindowTitle[] = "パーリンノイズ";

const int kWindowWidth = 1280;//ウィンドウの幅
const int kWindowHeigh = 720;//ウィンドウの高さ
const int kBlockSize = 16;
const Vector2Int mapSize = { 80,45 };



int permutation[512];

// フェード 6t^5 - 15t^4 + 10t^3
float Fade(float t) {
	return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

// 線形補間 t=0.0のときa、t=1.0のときbを返す
float Lerp(float a, float b, float t) {
	return a + t * (b - a);
}

// 勾配との内積
// hashの下位2ビットで4方向の勾配を選ぶ
float Grad(int hash, float x, float y) {
	switch (hash & 3) {
	case 0: return  x + y;// 勾配( 1, 1)
	case 1: return -x + y;// 勾配(-1, 1)
	case 2: return  x - y;// 勾配( 1,-1)
	case 3: return -x - y;// 勾配(-1,-1)
	}
	return 0.0f;
}

// ノイズ本体
float Noise(Vector2 pos) {
	int X = (int)floorf(pos.x) & 255;
	int Y = (int)floorf(pos.y) & 255;

	pos.x -= floorf(pos.x);
	pos.y -= floorf(pos.y);

	float u = Fade(pos.x);
	float v = Fade(pos.y);

	int aa = permutation[permutation[X] + Y];// 左下
	int ba = permutation[permutation[X + 1] + Y];// 右下
	int ab = permutation[permutation[X] + Y + 1];// 左上
	int bb = permutation[permutation[X + 1] + Y + 1];// 右上

	float bottom = Lerp(Grad(aa, pos.x, pos.y), Grad(ba, pos.x - 1.0f, pos.y), u);
	float top = Lerp(Grad(ab, pos.x, pos.y - 1.0f), Grad(bb, pos.x - 1.0f, pos.y - 1.0f), u);
	
	return Lerp(bottom, top, v);
}

// シード値で置換テーブルを初期化
void InitPermutation(unsigned int seed) {
	srand(seed);

	int perm[256];
	for (int i = 0; i < 256; i++) {
		perm[i] = i;
	}
	// Fisher-Yatesシャッフル
	for (int i = 255; i > 0; i--) {
		int j = rand() % (i + 1);
		int tmp = perm[i];
		perm[i] = perm[j];
		perm[j] = tmp;
	}
	// 2倍に複製
	for (int i = 0; i < 512; i++) {
		permutation[i] = perm[i & 255];
	}
}


// fBm
// 戻り値0.0~1.0
float fBm(Vector2 pos, int octaves) {
	float value = 0.0f;
	float amplitude = 1.0f;	// 振幅
	float frequency = 1.0f;	// 周波数
	float max = 0.0f;		// 正規化用

	for (int i = 0; i < octaves; i++) {
		Vector2 p = { pos.x * frequency,pos.y * frequency };
		value += Noise(p) * amplitude;

		max += amplitude;
		amplitude *= 0.5f;	// 振幅を半分に
		frequency *= 2.0f;	// 周波数を2倍に
	}
	// -1~1 を 0~1 に変換
	return (value / max + 1.0f) / 2.0f;
}



// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, kWindowWidth, kWindowHeigh);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	unsigned int seed = 998877;  // シード値
	InitPermutation(seed);


	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///





		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		
#ifdef USE_IMGUI
		/*ImGui::Begin("a");
		
		if (ImGui::Button("shuffle")) {
			
		};
		ImGui::End();*/
#endif 

		
		
		float scale = 0.05f;

		for (int by = 0; by < mapSize.y; by++) {
			for (int bx = 0; bx < mapSize.x; bx++) {
				// ブロックごとにノイズ値を1回だけ取得
				Vector2 pos = { bx * scale, by * scale };
				float h = fBm(pos, 6);

				// 高さ値を色に変換
				/*int r, g, b;
				if (h < 0.30f) { r = 30;  g = 80;  b = 180; 
				} else if (h < 0.40f) { r = 60;  g = 120; b = 200;
				} else if (h < 0.45f) { r = 210; g = 190; b = 140;
				} else if (h < 0.65f) { r = 80;  g = 140; b = 60; 
				} else if (h < 0.80f) { r = 100; g = 80;  b = 50; 
				} else if (h < 0.90f) { r = 130; g = 110; b = 90;
				} else { r = 240; g = 240; b = 255; }*/

				int gray = (int)(h * 255.0f);
				unsigned int color = ((gray & 0xFF) << 24) |
					((gray & 0xFF) << 16) |
					((gray & 0xFF) << 8) |
					0xFF;

				/*unsigned int color = ((r & 0xFF) << 24) |
					((g & 0xFF) << 16) |
					((b & 0xFF) << 8) |
					0xFF;*/

				// ブロックの描画
				Novice::DrawBox(
					bx * kBlockSize,
					by * kBlockSize,
					kBlockSize,
					kBlockSize,
					0.0f,
					color,
					kFillModeSolid
				);
			}
		}



		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
