#!/usr/bin/env python3
"""Generate local test speech without a cloud service."""
import pathlib
import shutil
import subprocess
import tempfile

def main():
    tts = shutil.which("espeak-ng") or shutil.which("espeak")
    ffmpeg = shutil.which("ffmpeg")
    if not tts or not ffmpeg:
        raise RuntimeError("Install espeak-ng and ffmpeg")
    out = pathlib.Path("main/boards/mundo3ddm-miguel/private/miguel_speech_data.h")
    phrases={"morning":"Bom dia!", "afternoon":"Boa tarde!", "evening":"Boa noite!",
             "birthday":"Parabéns! Feliz aniversário!"}
    lines=["#pragma once","#include <string_view>","namespace miguel_speech_data {"]
    with tempfile.TemporaryDirectory() as td:
        for key,phrase in phrases.items():
            wav=pathlib.Path(td)/"clip.wav"
            ogg=pathlib.Path(td)/"clip.ogg"
            subprocess.run([tts,"-v","pt-br","-s","155","-w",str(wav),phrase],check=True)
            subprocess.run([ffmpeg,"-nostdin","-loglevel","error","-y","-i",str(wav),"-ac","1","-ar","16000","-c:a","libopus","-b:a","20k","-frame_duration","60",str(ogg)],check=True)
            data=ogg.read_bytes()
            if not data.startswith(b"OggS") or not 0<len(data)<65536: raise RuntimeError("Invalid Ogg")
            lines.append(f"inline constexpr unsigned char {key}_bytes[] = {{")
            lines.extend("    "+",".join(f"0x{x:02x}" for x in data[i:i+16])+"," for i in range(0,len(data),16))
            lines.append("};")
            lines.append(f"inline const std::string_view {key}(reinterpret_cast<const char*>({key}_bytes),sizeof({key}_bytes));")
    lines.append("}")
    out.parent.mkdir(parents=True,exist_ok=True)
    out.write_text("\n".join(lines)+"\n",encoding="utf-8")
if __name__=="__main__": main()
