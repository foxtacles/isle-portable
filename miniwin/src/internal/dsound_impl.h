#pragma once

#include "miniwin/dsound.h"

#include <SDL3/SDL.h>
#include <atomic>
#include <miniaudio.h>
#include <vector>

struct DirectSoundImpl;
struct DirectSoundBufferImpl;

struct DirectSoundBufferSource {
	ma_data_source_base m_base;
	DirectSoundBufferImpl* m_buffer;
};

struct DirectSoundBufferImpl : public IDirectSoundBuffer {
	DirectSoundBufferImpl(DirectSoundImpl* ds, DWORD flags);
	~DirectSoundBufferImpl() override;
	HRESULT Init(LPCDSBUFFERDESC desc);

	// IUnknown interface
	HRESULT QueryInterface(const GUID& riid, void** ppvObject) override;

	// IDirectSoundBuffer interface
	HRESULT GetCurrentPosition(LPDWORD lpdwCurrentPlayCursor, LPDWORD lpdwCurrentWriteCursor) override;
	HRESULT GetFrequency(LPDWORD lpdwFrequency) override;
	HRESULT GetStatus(LPDWORD lpdwStatus) override;
	HRESULT Lock(
		DWORD dwOffset,
		DWORD dwBytes,
		LPVOID* ppvAudioPtr1,
		LPDWORD pdwAudioBytes1,
		LPVOID* ppvAudioPtr2,
		LPDWORD pdwAudioBytes2,
		DWORD dwFlags
	) override;
	HRESULT Play(DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags) override;
	HRESULT SetCurrentPosition(DWORD dwNewPosition) override;
	HRESULT SetFormat(LPCWAVEFORMATEX pcfxFormat) override;
	HRESULT SetVolume(LONG lVolume) override;
	HRESULT SetFrequency(DWORD dwFrequency) override;
	HRESULT Stop() override;
	HRESULT Unlock(LPVOID pvAudioPtr1, DWORD dwAudioBytes1, LPVOID pvAudioPtr2, DWORD dwAudioBytes2) override;
	HRESULT Restore() override;

private:
	static ma_result OnRead(
		ma_data_source* pDataSource,
		void* pFramesOut,
		ma_uint64 frameCount,
		ma_uint64* pFramesRead
	);
	static ma_result OnSeek(ma_data_source* pDataSource, ma_uint64 frameIndex);
	static ma_result OnGetDataFormat(
		ma_data_source* pDataSource,
		ma_format* pFormat,
		ma_uint32* pChannels,
		ma_uint32* pSampleRate,
		ma_channel* pChannelMap,
		size_t channelMapCap
	);
	ma_uint64 Read(float* out, ma_uint64 frameCount);
	void ConvertFrames(float* out, ma_uint32 pos, ma_uint32 count, bool silent);

	static const ma_data_source_vtable g_vtable;

	DirectSoundImpl* m_ds;
	DWORD m_flags;
	WAVEFORMATEX m_format;
	Uint8* m_data;
	DWORD m_size;
	ma_uint32 m_bytesPerFrame;
	ma_uint32 m_frameCount;
	ma_uint32 m_halfFrames;
	ma_uint32 m_outChannels;
	DirectSoundBufferSource m_source;
	ma_sound m_sound;
	bool m_sourceInit;
	bool m_soundInit;
	DWORD m_frequency;

	std::atomic<ma_uint32> m_cursor;
	std::atomic<ma_uint32> m_seek;
	std::atomic<bool> m_looping;
	std::atomic<ma_uint32> m_state;
	std::atomic<bool> m_ring;
	bool m_firstHalfWritten;
	std::atomic<bool> m_fresh[2];
};

struct DirectSoundPrimaryBufferImpl : public IDirectSoundBuffer {
	DirectSoundPrimaryBufferImpl(DirectSoundImpl* ds, DWORD flags);
	~DirectSoundPrimaryBufferImpl() override;

	// IUnknown interface
	HRESULT QueryInterface(const GUID& riid, void** ppvObject) override;

	// IDirectSoundBuffer interface
	HRESULT GetCurrentPosition(LPDWORD lpdwCurrentPlayCursor, LPDWORD lpdwCurrentWriteCursor) override;
	HRESULT GetFrequency(LPDWORD lpdwFrequency) override;
	HRESULT GetStatus(LPDWORD lpdwStatus) override;
	HRESULT Lock(
		DWORD dwOffset,
		DWORD dwBytes,
		LPVOID* ppvAudioPtr1,
		LPDWORD pdwAudioBytes1,
		LPVOID* ppvAudioPtr2,
		LPDWORD pdwAudioBytes2,
		DWORD dwFlags
	) override;
	HRESULT Play(DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags) override;
	HRESULT SetCurrentPosition(DWORD dwNewPosition) override;
	HRESULT SetFormat(LPCWAVEFORMATEX pcfxFormat) override;
	HRESULT SetVolume(LONG lVolume) override;
	HRESULT SetFrequency(DWORD dwFrequency) override;
	HRESULT Stop() override;
	HRESULT Unlock(LPVOID pvAudioPtr1, DWORD dwAudioBytes1, LPVOID pvAudioPtr2, DWORD dwAudioBytes2) override;
	HRESULT Restore() override;

private:
	DirectSoundImpl* m_ds;
	DWORD m_flags;
};

struct DirectSoundImpl : public IDirectSound {
	DirectSoundImpl();
	~DirectSoundImpl() override;

	// IDirectSound interface
	HRESULT CreateSoundBuffer(LPCDSBUFFERDESC pcDSBufferDesc, LPDIRECTSOUNDBUFFER* ppDSBuffer, LPUNKNOWN pUnkOuter)
		override;
	HRESULT GetCaps(LPDSCAPS pDSCaps) override;
	HRESULT SetCooperativeLevel(HWND hwnd, DWORD dwLevel) override;

	ma_engine* GetEngine();
	void SetChannels(ma_uint32 channels);

	SDL_Mutex* m_mutex;

private:
	void Render(ma_uint32 frameCount, SDL_AudioStream* stream);
	static void SDLCALL
	AudioStreamCallback(void* userdata, SDL_AudioStream* stream, int additionalAmount, int totalAmount);
	static Uint32 SDLCALL PumpCallback(void* userdata, SDL_TimerID timerID, Uint32 interval);

	ma_engine m_engine;
	bool m_engineInit;
	ma_uint32 m_channels;
	SDL_AudioStream* m_stream;
	SDL_TimerID m_pumpTimer;
	Uint64 m_pumpTicks;
	Uint64 m_pumpRemainder;
	std::vector<float> m_mixBuffer;
};
