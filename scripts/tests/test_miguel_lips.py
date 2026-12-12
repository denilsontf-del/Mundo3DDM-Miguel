import pathlib
import shutil
import subprocess
import tempfile
import unittest

class MiguelLipsTest(unittest.TestCase):
    def test_pcm_level_silence_and_pose(self):
        compiler = shutil.which("g++")
        if not compiler:
            self.skipTest("requires g++")
        root = pathlib.Path(__file__).resolve().parents[2]
        header_dir = root / "main/boards/mundo3ddm-miguel"
        source = r'''
#include "miguel_lips.h"
#include <cassert>
using namespace miguel_lips;
int main() {
    const int16_t silence[] = {0,0,0,0};
    const int16_t extrema[] = {-32768,32767};
    const int16_t signal[] = {-1000,1000,-1000,1000};
    assert(MeanMagnitude(nullptr, 0) == 0);
    assert(MeanMagnitude(silence, 4) == 0);
    assert(MeanMagnitude(extrema, 2) == 32767);
    assert(MeanMagnitude(signal, 4) == 1000);
    assert(Pose(0) == -1);
    assert(Pose(180) == 0);
    assert(Pose(450) == 1);
    assert(Pose(950) == 2);
    assert(Pose(1900) == 3);
    assert(Pose(3800) == 4);
    assert(FreshLevel(1000, 100, 260) == 1000);
    assert(FreshLevel(1000, 100, 261) == 0);
    assert(FreshLevel(1000, 0xfffffff0u, 5u) == 1000);
    assert(Smooth(0, 4000) == 3000);
    assert(Smooth(3000, 1000) == 2333);
}
'''
        with tempfile.TemporaryDirectory() as td:
            cpp = pathlib.Path(td) / "test.cc"
            exe = pathlib.Path(td) / "test"
            cpp.write_text(source, encoding="utf-8")
            subprocess.run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror",
                            "-I", str(header_dir), str(cpp), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)

if __name__ == "__main__":
    unittest.main()
