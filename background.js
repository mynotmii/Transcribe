// background.js
importScripts('worker.js');   // Whisper worker (WASM import inside)

let isActive = false;
let whisperWorker = null;

chrome.action.onClicked.addListener(() => {
  isActive = !isActive;
  if (isActive) startCapture(); else stopCapture();
});

async function startCapture() {
  const stream = await chrome.tabCapture.capture({
    audio: true,
    video: false,
  }, onStream);
}

function onStream(stream) {
  const source = new MediaStreamAudioSourceNode(new AudioContext(), {mediaStream: stream});
  const processor = new MediaStreamAudioProcessingNode(source.context, { numberOfChannels: 1, bufferSize: 4096 });
  source.connect(processor).connect(source.context.destination);

  processor.onaudioprocess = (e) => {
    const audio = e.inputBuffer.getChannelData(0);
    whisperWorker.postMessage(audio);
  };

  // Forward transcription back to content
  whisperWorker.onmessage = (msg) => {
    chrome.tabs.query({active: true, currentWindow: true}, (tabs) => {
      chrome.tabs.sendMessage(tabs[0].id, { type: 'TRANSCRIPTION', text: msg.data });
    });
  };
}

function stopCapture() {
  // Stop all active streams & workers
  if (whisperWorker) { whisperWorker.terminate(); whisperWorker = null; }
  // (In a real extension, we would also kill chrome.tabCapture streams)
}
