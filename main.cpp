#include <Novice.h>
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vector.h"

#ifdef USE_IMGUI
#include <imgui.h>
#endif



const char kWindowTitle[] = "バイオームマップ生成";

const int kWindowWidth = 1280;//ウィンドウの幅
const int kWindowHeigh = 720;//ウィンドウの高さ
const int kBlockSize = 16;

// スクリーン内のブロック数
const int kScreenBlockWidth = kWindowWidth / kBlockSize;
const int kScreenBlockHeigh = kWindowHeigh / kBlockSize;


// バイオーム種類
enum class Biome {
	TheVoid,// 奈落
	Plains,// 平原
	SunflowerPlains,// ひまわり平原
	SnowyPlains,// 雪原
	IceSpikes,// 氷樹
	Desert,// 砂漠
	Swamp,// 沼地
	MangroveSwamp,// マングローブの沼地
	Forest,// 森林
	FlowerForest,// 花の森
	BirchForest,// シラカバの森
	DarkForest,// 暗い森
	OldGrowthBirchForest,// シラカバの原生林
	OldGrowthPineTaiga,// 松の原生林
	OldGrowthSpruceTaiga,// トウヒの原生林
	Taiga,// タイガ
	SnowyTaiga,// 雪のタイガ
	Savanna,// サバンナ
	SavannaPlateau,// サバンナの高原
	WindsweptHills,// 吹きさらしの丘
	WindsweptGravellyHills,// 吹きさらしの森
	WindsweptForest,// 吹きさらしの森
	WindsweptSavanna,// 吹きさらしのサバンナ
	Jungle,// ジャングル
	SparseJungle,// まばらなジャングル
	BambooJungle,// 竹林
	Badlands,// 荒野
	ErodedBadlands,// 浸食された荒野
	WoodedBadlands,// 森のある荒野
	Meadow,// 草地
	Grove,// 林
	SnowySlopes,// 雪の斜面
	FrozenPeaks,// 凍った山頂
	JaggedPeaks,// 尖った山頂
	StonyPeaks,// 石だらけの山頂
	River,// 川
	FrozenRiver,// 凍った川
	Beach,// 砂浜
	SnowyBeach,// 雪の砂浜
	StonyShore,// 石だらけの海岸
	WarmOcean,// 暖かい海
	LukewarmOcean,// ぬるい海
	DeepLukewarmOcean,// ぬるい深海
	Ocean,// 海洋
	DeepOcean,// 深海
	ColdOcean,// 冷たい海
	DeepColdOcean,// 冷たい深海
	FrozenOcean,// 凍った海
	DeepFrozenOcean,// 凍った深海
	MushroomFields,// キノコ島
};


struct PermTable {
	int table[512];
};

struct BiomePoint {
	Biome biome;
	float continentalness;// 大陸性
	float temperature;// 気温
	float humidity;// 温度
	float erosion;// 浸食
	float weirdness;// 奇異
	float peaksAndValleys;// 山と谷
};

// バイオームパラメータ表
const BiomePoint kBiomePoints[] = {
	// 海
	{ Biome::WarmOcean,				-0.62f  ,0.775f ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::LukewarmOcean,			-0.3225f,0.375f ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::DeepLukewarmOcean,		-0.7525f,0.375f ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::Ocean,					-0.3225f,0.025f ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::DeepOcean,				-0.7525f,0.025f ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::ColdOcean,				-0.3225f,-0.3f  ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::DeepColdOcean,			-0.7525f,-0.3f  ,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::FrozenOcean,			-0.3225f,-0.725f,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::DeepFrozenOcean,		-0.7525f,-0.725f,0.0f	,0.0f	,0.0f	,0.0f},
	{ Biome::MushroomFields,		-1.125f ,0.0f	,0.0f	,0.0f	,0.0f	,0.0f},
	
	/*--------------------
			  谷
	--------------------*/
	// 凍った川と河川
	{ Biome::FrozenRiver,			-0.15f	,-0.725f,0.0f	,0.0f	,0.0f	,-0.925f},
	{ Biome::River,					-0.15f	,0.275f	,0.0f	,0.0f	,0.0f	,-0.925f},
	{ Biome::FrozenRiver,			-0.04f	,-0.725f,0.0f	,-0.225f,0.0f	,-0.925f},
	{ Biome::River,					-0.04f	,0.275f	,0.0f	,-0.225f,0.0f	,-0.925f},
	{ Biome::FrozenRiver,			0.515f	,-0.725f,0.0f	,0.0875f,0.0f	,-0.925f},
	{ Biome::River,					0.515f	,0.275f	,0.0f	,0.0875f,0.0f	,-0.925f},
	{ Biome::FrozenRiver,			0.445f	,-0.725f,0.0f	,0.775f	,0.0f	,-0.925f},
	// 沼地、マングローブ
	{ Biome::Swamp,					0.445f	,-0.125f,0.0f	,0.775f	,0.0f	,-0.925f},
	{ Biome::MangroveSwamp,			0.445f	,0.6f	,0.0f	,0.775f	,0.0f	,-0.925f},
	
	/*
	// 中間系
	*/
	// T=0
	{ Biome::SnowyPlains,			0.515f	,-0.725f,-0.675f,-0.6875f,-0.5f	,-0.925f},
	{ Biome::IceSpikes,				0.515f	,-0.725f,-0.675f,-0.6875f,0.5f	,-0.925f},
	{ Biome::SnowyPlains,			0.515f	,-0.725f,-0.225f,-0.6875f,0.0f	,-0.925f},
	{ Biome::SnowyPlains,			0.515f	,-0.725f,0.0f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::SnowyTaiga,			0.515f	,-0.725f,0.0f	,-0.6875f,0.5f	,-0.925f},
	{ Biome::SnowyTaiga,			0.515f	,-0.725f,0.2f	,-0.6875f,0.0f	,-0.925f},
	{ Biome::Taiga,					0.515f	,-0.725f,0.65f	,-0.6875f,0.0f	,-0.925f},
	// T=1
	{ Biome::Plains,				0.515f	,-0.3f	,-0.675f,-0.6875f,-0.5f	,-0.925f},
	{ Biome::Plains,				0.515f	,-0.3f	,-0.225f,-0.6875f,0.0f	,-0.925f},
	{ Biome::Forest,				0.515f	,-0.125f,0.0f	,-0.6875f,0.0f	,-0.925f},
	{ Biome::Taiga,					0.515f	,-0.3f	,0.2f	,-0.6875f,0.0f	,-0.925f},
	{ Biome::OldGrowthSpruceTaiga,	0.515f	,-0.3f	,0.65f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::OldGrowthPineTaiga,	0.515f	,-0.3f	,0.65f	,-0.6875f,0.5f	,-0.925f},
	// T=2
	{ Biome::FlowerForest,			0.515f	,0.025f	,-0.675f,-0.6875f,-0.5f	,-0.925f},
	{ Biome::SunflowerPlains,		0.515f	,0.025f	,-0.675f,-0.6875f,0.5f	,-0.925f},
	{ Biome::Plains,				0.515f	,0.025f	,-0.225f,-0.6875f,0.0f	,-0.925f},
	{ Biome::BirchForest,			0.515f	,0.025f	,0.2f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::OldGrowthBirchForest,	0.515f	,0.025f	,0.2f	,-0.6875f,0.5f	,-0.925f},
	{ Biome::DarkForest,			0.515f	,0.025f	,0.65f	,-0.6875f,0.0f	,-0.925f},
	// T=3
	{ Biome::Savanna,				0.515f	,0.375f	,-0.55f	,-0.6875f,0.0f	,-0.925f},
	{ Biome::Forest,				0.515f	,0.375f	,0.0f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::Plains,				0.515f	,0.375f	,0.0f	,-0.6875f,0.5f	,-0.925f},
	{ Biome::Jungle,				0.515f	,0.375f	,0.2f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::SparseJungle,			0.515f	,0.375f	,0.2f	,-0.6875f,0.5f	,-0.925f},
	{ Biome::Jungle,				0.515f	,0.375f	,0.65f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::BambooJungle,			0.515f	,0.375f	,0.65f	,-0.6875f,0.5f	,-0.925f},

	/*
	// 荒野系
	*/
	{ Biome::Badlands,				0.515f	,0.775f	,-0.55f	,-0.6875f,-0.5f	,-0.925f},
	{ Biome::ErodedBadlands,		0.515f	,0.775f	,-0.55f	,-0.6875f,0.5f	,-0.925f},
	{ Biome::Badlands,				0.515f	,0.775f	,0.0f	,-0.6875f,0.0f	,-0.925f},
	{ Biome::WoodedBadlands,		0.515f	,0.775f	,0.55f	,-0.6875f,0.0f	,-0.925f},


	/*--------------------
			 低地
	--------------------*/
	{Biome::StonyShore,				-0.15f	,0.0f	,0.0f	,-0.61125f,0.0f	,-0.725f},


	{ Biome::SnowyBeach,		    -0.15f	,-0.725f,0.0f	,0.11375f,0.0f	,-0.725f},
	{ Biome::Beach,					-0.15f	,0.05f	,0.0f	,0.11375f,0.0f	,-0.725f},
	{ Biome::Desert,				-0.15f	,0.77f  ,0.0f	,0.11375f,0.0f	,-0.725f},




	
};

// バイオーム表示
const char* BiomeTextDisplay(Biome biome) {
	switch (biome)
	{
	case Biome::TheVoid:				return "TheVoid";
	case Biome::Plains:					return "Plains";
	case Biome::SunflowerPlains:		return "SunflowerPlains";
	case Biome::SnowyPlains:			return "SnowyPlains";
	case Biome::IceSpikes:				return "IceSpikes";
	case Biome::Desert:					return "Desert";
	case Biome::Swamp:					return "Swamp";
	case Biome::MangroveSwamp:			return "MangroveSwamp";
	case Biome::Forest:					return "Forest";
	case Biome::FlowerForest:			return "FlowerForest";
	case Biome::BirchForest:			return "BirchForest";
	case Biome::DarkForest:				return "DarkForest";
	case Biome::OldGrowthBirchForest:	return "OldGrowthBirchForest";
	case Biome::OldGrowthPineTaiga:		return "OldGrowthPineTaiga";
	case Biome::OldGrowthSpruceTaiga:	return "OldGrowthSpruceTaiga";
	case Biome::Taiga:					return "Taiga";
	case Biome::SnowyTaiga:				return "SnowyTaiga";
	case Biome::Savanna:				return "Savanna";
	case Biome::SavannaPlateau:			return "SavannaPlateau";
	case Biome::WindsweptHills:			return "WindsweptHills";
	case Biome::WindsweptGravellyHills:	return "WindsweptGravellyHills";
	case Biome::WindsweptForest:		return "WindsweptForest";
	case Biome::WindsweptSavanna:		return "WindsweptSavanna";
	case Biome::Jungle:					return "Jungle";
	case Biome::SparseJungle:			return "SparseJungle";
	case Biome::BambooJungle:			return "BambooJungle";
	case Biome::Badlands:				return "Badlands";
	case Biome::ErodedBadlands:			return "ErodedBadlands";
	case Biome::WoodedBadlands:			return "WoodedBadlands";
	case Biome::Meadow:					return "Meadow";
	case Biome::Grove:					return "Grove";
	case Biome::SnowySlopes:			return "SnowySlopes";
	case Biome::FrozenPeaks:			return "FrozenPeaks";
	case Biome::JaggedPeaks:			return "JaggedPeaks";
	case Biome::StonyPeaks:				return "StonyPeaks";
	case Biome::River:					return "River";
	case Biome::FrozenRiver:			return "FrozenRiver";
	case Biome::Beach:					return "Beach";
	case Biome::SnowyBeach:				return "SnowyBeach";
	case Biome::StonyShore:				return "StonyShore";
	case Biome::WarmOcean:				return "WarmOcean";
	case Biome::LukewarmOcean:			return "LukewarmOcean";
	case Biome::DeepLukewarmOcean:		return "DeepLukewarmOcean";
	case Biome::Ocean:					return "Ocean";
	case Biome::DeepOcean:				return "DeepOcean";
	case Biome::DeepColdOcean:			return "DeepColdOcean";
	case Biome::FrozenOcean:			return "FrozenOcean";
	case Biome::ColdOcean:				return "ColdOcean";
	case Biome::DeepFrozenOcean:		return "DeepFrozenOcean";
	case Biome::MushroomFields:			return "MushroomFields";
	default:							return "Unknown";
	}


}


// 最も近いバイオームを探索
Biome ClassifyBiome(float c, float t, float h, float e, float w) {
	// 一番近かったものを記録(初期値=最大)
	float bestDist = FLT_MAX;
	Biome best = Biome::Ocean;

	// 山と谷
	float pv = 1.0f - fabsf(3.0f * fabsf(w) - 2.0f);

	for (const auto& p : kBiomePoints) {
		float dc = c - p.continentalness;
		float dt = t - p.temperature;
		float dh = h - p.humidity;
		float de = e - p.erosion;
		float dw = w - p.weirdness;
		float dpv = pv - p.peaksAndValleys;
		float dist = dc * dc + dt * dt + dh * dh + de * de + dw * dw + dpv * dpv;
		// 最も近いバイオームに変更
		if (dist < bestDist) {
			bestDist = dist;
			best = p.biome;
		}
	}
	return best;
}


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
float Noise(const PermTable& pt, Vector2 pos) {
	int X = (int)floorf(pos.x) & 255;
	int Y = (int)floorf(pos.y) & 255;

	pos.x -= floorf(pos.x);
	pos.y -= floorf(pos.y);

	float u = Fade(pos.x);
	float v = Fade(pos.y);

	int aa = pt.table[pt.table[X] + Y];// 左下
	int ba = pt.table[pt.table[X + 1] + Y];// 右下
	int ab = pt.table[pt.table[X] + Y + 1];// 左上
	int bb = pt.table[pt.table[X + 1] + Y + 1];// 右上

	float bottom = Lerp(Grad(aa, pos.x, pos.y), Grad(ba, pos.x - 1.0f, pos.y), u);
	float top = Lerp(Grad(ab, pos.x, pos.y - 1.0f), Grad(bb, pos.x - 1.0f, pos.y - 1.0f), u);

	return Lerp(bottom, top, v);
}

// シード値で置換テーブルを初期化
void InitPermutation(PermTable& pt, int seed) {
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
		pt.table[i] = perm[i & 255];
	}
}

// fBm
// 戻り値0.0~1.0
float fBm(const PermTable& pt, Vector2 pos, int octaves) {
	float value = 0.0f;
	float amplitude = 1.0f;	// 振幅
	float frequency = 1.0f;	// 周波数
	float max = 0.0f;		// 正規化用

	for (int i = 0; i < octaves; i++) {
		Vector2 p = { pos.x * frequency,pos.y * frequency };
		value += Noise(pt, p) * amplitude;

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

	
	Vector2 cameraPos = { 0.0f,0.0f };// カメラ
	
	Vector2Int mousePos = { 0,0 };// マウス位置

	int changeSeed = 0;  // シード値
	int seed = 998877;


	PermTable continentalnessPt;// 大陸性
	PermTable temperaturePt;	// 気温
	PermTable humidityPt;		// 温度
	PermTable erosionPt;		// 浸食
	PermTable weirdnessPt;		// 奇異


	// シード値によりテーブル初期化
	InitPermutation(continentalnessPt, seed);
	InitPermutation(temperaturePt, seed + 1);
	InitPermutation(humidityPt, seed + 2);
	InitPermutation(erosionPt, seed + 3);
	InitPermutation(weirdnessPt, seed + 4);

	// 変化小0.0001~0.1変化大
	float continentalnessScale = 0.008f;	// 大陸性スケール
	float climateScale = 0.015f;			// 気候スケール
	float erosionScale = 0.02f;				// 浸食性スケール
	float weirdnessScale = 0.03f;			// 奇異性スケール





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

		if (keys[DIK_W]) {
			cameraPos.y -= 1.0f;
		}
		if (keys[DIK_A]) {
			cameraPos.x -= 1.0f;
		}
		if (keys[DIK_S]) {
			cameraPos.y += 1.0f;
		}
		if (keys[DIK_D]) {
			cameraPos.x += 1.0f;
		}

		// マウス座標
		Novice::GetMousePosition(&mousePos.x, &mousePos.y);
		Vector2Int mouseBlockPos = { mousePos.x / kBlockSize,mousePos.y / kBlockSize };
		Vector2 mouseWorldPos = {
			mouseBlockPos.x + cameraPos.x - kScreenBlockWidth / 2,
			mouseBlockPos.y + cameraPos.y - kScreenBlockHeigh / 2 
		};
		// ノイズ取得
		float mouseContinentalness = fBm(continentalnessPt,
			{ mouseWorldPos.x * continentalnessScale,mouseWorldPos.y * continentalnessScale }, 4) * 2.0f - 1.0f;
		float mouseTemperature = fBm(temperaturePt,
			{ mouseWorldPos.x * climateScale ,mouseWorldPos.y * climateScale }, 4) * 2.0f - 1.0f;
		float mouseHumidity = fBm(humidityPt,
			{ mouseWorldPos.x * climateScale,mouseWorldPos.y * climateScale }, 4) * 2.0f - 1.0f;
		float mouseErosion = fBm(erosionPt,
			{ mouseWorldPos.x * erosionScale ,mouseWorldPos.y * erosionScale }, 4) * 2.0f - 1.0f;
		float mouseWeirdness = fBm(weirdnessPt,
			{ mouseWorldPos.x * weirdnessScale ,mouseWorldPos.y * weirdnessScale }, 4) * 2.0f - 1.0f;

		Biome mouseBiome = ClassifyBiome(mouseContinentalness, mouseTemperature, mouseHumidity, mouseErosion, mouseWeirdness);


		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///


#ifdef USE_IMGUI
		ImGui::Begin("Settings");
		
		ImGui::Text("Biome : %s", BiomeTextDisplay(mouseBiome));
		ImGui::Text("Seed : %d", seed);

		ImGui::InputInt("SeedInput", &changeSeed);

		if (ImGui::Button("SetSeed")) {

			if (changeSeed < 0) {
				changeSeed= changeSeed * -1;
			}

			seed = changeSeed;
			// シード値によりテーブル初期化
			InitPermutation(continentalnessPt, seed);
			InitPermutation(temperaturePt, seed + 1);
			InitPermutation(humidityPt, seed + 2);
			InitPermutation(erosionPt, seed + 3);
			InitPermutation(weirdnessPt, seed + 4);

		};
		ImGui::End();
#endif 


		for (int sy = 0; sy < kScreenBlockHeigh; sy++) {
			for (int sx = 0; sx < kScreenBlockWidth; sx++) {


				float bx = sx + cameraPos.x - kScreenBlockWidth / 2;
				float by = sy + cameraPos.y - kScreenBlockHeigh / 2;

				// ブロックごとにノイズ値を1回だけ取得
				float continentalness = fBm(continentalnessPt,
					{ bx * continentalnessScale,by * continentalnessScale }, 4) * 2.0f - 1.0f;
				float temperature = fBm(temperaturePt,
					{ bx * climateScale ,by * climateScale }, 4) * 2.0f - 1.0f;
				float humidity = fBm(humidityPt,
					{ bx * climateScale,by * climateScale }, 4) * 2.0f - 1.0f;
				float erosion = fBm(erosionPt,
					{ bx * erosionScale ,by * erosionScale }, 4) * 2.0f - 1.0f;
				float weirdness = fBm(weirdnessPt,
					{ bx * weirdnessScale ,by * weirdnessScale }, 4) * 2.0f - 1.0f;



				Biome biome = ClassifyBiome(continentalness, temperature, humidity, erosion, weirdness);

				unsigned int color;
				switch (biome)
				{
				case Biome::TheVoid:				color = 0x000000FF; break;
				case Biome::Plains:					color = 0x8DB360FF; break;
				case Biome::SunflowerPlains:		color = 0xB5DB88FF; break;
				case Biome::SnowyPlains:			color = 0xFFFFFFFF; break;
				case Biome::IceSpikes:				color = 0xB4DCDCFF; break;
				case Biome::Desert:					color = 0xFA9418FF; break;
				case Biome::Swamp:					color = 0x07F9B2FF; break;
				case Biome::MangroveSwamp:			color = 0x24C48EFF; break;
				case Biome::Forest:					color = 0x056621FF; break;
				case Biome::FlowerForest:			color = 0x2D8E49FF; break;
				case Biome::BirchForest:			color = 0x307444FF; break;
				case Biome::DarkForest:				color = 0x40511AFF; break;
				case Biome::OldGrowthBirchForest:	color = 0x589C6CFF; break;
				case Biome::OldGrowthPineTaiga:		color = 0x596651FF; break;
				case Biome::OldGrowthSpruceTaiga:	color = 0x818E79FF; break;
				case Biome::Taiga:					color = 0x0B6659FF; break;
				case Biome::SnowyTaiga:				color = 0x31554AFF; break;
				case Biome::Savanna:				color = 0xBDB25FFF; break;
				case Biome::SavannaPlateau:			color = 0xA79D64FF; break;
				case Biome::WindsweptHills:			color = 0x606060FF; break;
				case Biome::WindsweptGravellyHills:	color = 0x888888FF; break;
				case Biome::WindsweptForest:		color = 0x22551CFF; break;
				case Biome::WindsweptSavanna:		color = 0xE5DA87FF; break;
				case Biome::Jungle:					color = 0x537B09FF; break;
				case Biome::SparseJungle:			color = 0x628B17FF; break;
				case Biome::BambooJungle:			color = 0x768E14FF; break;
				case Biome::Badlands:				color = 0xD94515FF; break;
				case Biome::ErodedBadlands:			color = 0xFF6D3DFF; break;
				case Biome::WoodedBadlands:			color = 0xB09765FF; break;
				case Biome::Meadow:					color = 0x8CA470FF; break;
				case Biome::Grove:					color = 0x92B2A0FF; break;
				case Biome::SnowySlopes:			color = 0xDAF1F1FF; break;
				case Biome::FrozenPeaks:			color = 0xEAFBFBFF; break;
				case Biome::JaggedPeaks:			color = 0xBABCB6FF; break;
				case Biome::StonyPeaks:				color = 0xD1D1D1FF; break;
				case Biome::River:					color = 0x0000FFFF; break;
				case Biome::FrozenRiver:			color = 0xA0A0FFFF; break;
				case Biome::Beach:					color = 0xFADE55FF; break;
				case Biome::SnowyBeach:				color = 0xFAF0C0FF; break;
				case Biome::StonyShore:				color = 0xA2A284FF; break;
				case Biome::WarmOcean:				color = 0x0000ACFF; break;
				case Biome::LukewarmOcean:			color = 0x000090FF; break;
				case Biome::DeepLukewarmOcean:		color = 0x000040FF; break;
				case Biome::Ocean:					color = 0x000070FF; break;
				case Biome::DeepOcean:				color = 0x000030FF; break;
				case Biome::ColdOcean:				color = 0x202070FF; break;
				case Biome::DeepColdOcean:			color = 0x202038FF; break;
				case Biome::FrozenOcean:			color = 0x7070D6FF; break;
				case Biome::DeepFrozenOcean:		color = 0x404090FF; break;
				case Biome::MushroomFields:			color = 0xFF00FFFF; break;
				default:               color = 0xFF00FFFF; break; // 未分類は目立つ色でデバッグ用
				}

				// ブロックの描画
				Novice::DrawBox(
					sx * kBlockSize,
					sy * kBlockSize,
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
