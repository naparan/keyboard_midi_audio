#include <iostream>
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <mmsystem.h>
#include "MIDIData.h"
#pragma comment( lib, "MIDIdata.lib" )
#pragma comment(lib, "winmm.lib")
#define 	ShibunOnpu  120	// 4分音符の長さ（固定）
#define 	NibunOnpu  240	// 2分音符の長さ（固定）
#define 	Velocity 	100	// 強さ（固定）
#define		TRACKS 8

int trackIndex = 0;
long TIME = 0;		// 時刻 0始まり
long duration = ShibunOnpu;

void initWater() {
	for (int i = 0; i < TRACKS; i++) {
		TCHAR cmd[128];
		wsprintf(cmd, TEXT("open \"water_1.wav\" alias water%d"), i);
		mciSendString(cmd, NULL, 0, NULL);
	}
}

void playWater() {
	TCHAR cmd[128];
	int i = trackIndex;
	trackIndex = (trackIndex + 1) % TRACKS;

	wsprintf(cmd, TEXT("seek water%d to start"), i);
	mciSendString(cmd, NULL, 0, NULL);
	wsprintf(cmd, TEXT("play water%d"), i);
	mciSendString(cmd, NULL, 0, NULL);
}

int main() {

	MIDIData* pMIDIData;
	MIDITrack* pMIDITrack;
	MIDIEvent* pMIDIEvsent;
	HMIDIOUT hMidiOut;
	midiOutOpen(&hMidiOut, MIDI_MAPPER, 0, 0, CALLBACK_NULL);
	initWater();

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
	MIDITrack_InsertTrackName(pMIDITrack, 0, L"scale"); 	// タイトル
	MIDITrack_InsertTempo(pMIDITrack, 0, 60000000 / 120);    // 速度
	MIDITrack_InsertProgramChange(pMIDITrack, 0, 0, 1);    // 楽器（ピアノ）
	midiOutShortMsg(hMidiOut, (0 << 16) | (0 << 8) | 0xC0);

	std::cout << "Press any key to play a note. Esc to exit." << std::endl;

	while (1) {
		if (_kbhit()) {
			int c = _getch();     // バッファから取り出す
			if (c == 27) break;   // ESCで終了
			printf("%c", (char)c);
			int note = 60 + (c % 13);
			MIDITrack_InsertNote(pMIDITrack, TIME, 0, note, Velocity, duration);
			TIME += duration;

			playWater();

		}
	}

	for (int i = 0; i < TRACKS; i++) {
		TCHAR cmd[128];
		wsprintf(cmd, TEXT("close water%d"), i);
		mciSendString(cmd, NULL, 0, NULL);
	}
	// トラックの終端	トータルの時間も指定する
	MIDITrack_InsertEndofTrack(pMIDITrack, TIME);
	//  MIDIデータとして保存
	MIDIData_SaveAsSMF(pMIDIData, L"out.mid");
	// データの削除
	MIDIData_Delete(pMIDIData);
	pMIDIData = NULL;
	midiOutClose(hMidiOut);
	return 0;
}
