#include <stdio.h>
#include "MIDIData.h"
#pragma comment( lib, "MIDIdata.lib" )
#define 	ShibunOnpu  120	// 4分音符の長さ（固定）
#define 	NibunOnpu  240	// 2分音符の長さ（固定）
#define 	Velocity 	100	// 強さ（固定）

long time = 0;		// 時刻 0始まり
long duration = ShibunOnpu;

#define 	C4 	60
#define 	D4 	62
#define 	E4 	64
#define 	F4 	65
#define 	G4 	67
#define 	A4 	69
#define 	B4 	71
#define 	C5 	72

int main(int argc, char* argv[])
{
	MIDIData* pMIDIData;
	MIDITrack* pMIDITrack;
	MIDIEvent* pMIDIEvent;

	// MIDIデータの生成(フォーマット0,トラック数1,TPQNベース,120)
	pMIDIData = MIDIData_Create(
		MIDIDATA_FORMAT0, 1, MIDIDATA_TPQNBASE, 120);
	if (pMIDIData == NULL) {
		printf("MIDIData作成エラー");
		return -1;
	}

	// 最初のトラックへのポインタ
	pMIDITrack = MIDIData_GetFirstTrack(pMIDIData);
	// 各種設定
	MIDITrack_InsertTrackName(pMIDITrack, 0, L"音階"); 	// タイトル
	MIDITrack_InsertTempo(pMIDITrack, 0, 60000000 / 120);	// 速度
															// 楽器の指定
	MIDITrack_InsertProgramChange(pMIDITrack, 0, 0, 1);	// 楽器（ピアノ）

														// 音符を挿入  時刻,　チャンネル,　キー, 強さ, 長さ
	MIDITrack_InsertNote(pMIDITrack, time, 0, C4, Velocity, duration); // ドC4
	time += duration;	// 時刻にdurationを足す
	MIDITrack_InsertNote(pMIDITrack, time, 0, D4, Velocity, duration); // レD4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, E4, Velocity, duration); // ミE4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, F4, Velocity, duration); // ファF4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, G4, Velocity, duration); // ソG4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, A4, Velocity, duration); // ラA4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, B4, Velocity, duration); // シB4
	time += duration;
	MIDITrack_InsertNote(pMIDITrack, time, 0, C5, Velocity, duration); // ドC5
	time += duration;
	// トラックの終端　トータルの時間も指定する
	MIDITrack_InsertEndofTrack(pMIDITrack, time);
	//  MIDIデータとして保存
	MIDIData_SaveAsSMF(pMIDIData, L"doremi.mid");
	// データの削除
	MIDIData_Delete(pMIDIData);
	pMIDIData = NULL;
}
