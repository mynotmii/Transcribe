voice-transcriber/
├── .env.example                  # Token, API keys, model/VAD config templates
├── pyproject.toml / package.json # Dependencies and scripts
├── README.md
│
├── config/
│   └── settings.py               # Sample rate, VAD threshold, min chunk duration, model size
│
├── ingest/
│   ├── discord_bot.py            # Slash/text commands (/join, /leave, /transcribe) & voice client
│   ├── discord_sink.py           # Per-user audio sink/stream reader with start timestamps
│   └── file_reader.py            # Local audio file/mic loader converted to 16 kHz mono PCM
│
├── audio/
│   ├── normalizer.py             # ffmpeg / PCM resampling & channel/format conversion
│   ├── vad_chunker.py            # Silero VAD + silence/pause splitter + short-blip filter
│   └── denoiser.py               # Optional light noise cleanup (kept toggleable)
│
├── stt/
│   ├── base.py                   # Common interface: transcribe_chunk(audio, sample_rate) -> text
│   ├── whisper_local.py          # faster-whisper implementation (CPU/GPU)
│   └── cloud_stt.py              # Optional cloud STT adapter
│
├── transcript/
│   ├── models.py                 # Dataclasses: Utterance(speaker_id, speaker_name, start, end, text)
│   ├── merger.py                 # Sorts utterances chronologically & formats speaker lines
│   └── storage.py                # Saves JSON, Markdown, or SQLite records
│
├── scripts/
│   └── test_local_audio.py       # CLI runner to test noisy sample files without Discord
│
└── data/
    ├── temp_chunks/              # Temporary WAV/PCM utterance segments (cleaned up after STT)
    └── transcripts/              # Final saved transcripts
