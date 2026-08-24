## Web extension overlay transcriber
Take audio from web browser and transcribe into readable text that sit on top of the video, not very accurate but is available ig, using Whisper for now

|-- manifest.json         # Extension descriptor
|-- background.js         # manage audio capture and transcription
|-- content.js            # Inject overlay onto page 
|-- src/
| |-- index.tsx           # React entry point 
| |-- App.tsx             # Main UI\
| |-- Transcriber         # Whop/Vosk wrapper (WASM)
| |-- styles.css 
|-- public/
| |-- whisper.cpp.wasm    # Pre-compiled
|-- package.json 
|-- webpack.config.js 
