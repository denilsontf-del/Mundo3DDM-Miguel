import pathlib
import shutil
import subprocess
import tempfile
import unittest

class MiguelMotionTest(unittest.TestCase):
    def test_posture_motion_and_debounce(self):
        compiler = shutil.which("g++")
        if not compiler:
            self.skipTest("requires g++")
        header = pathlib.Path(__file__).resolve().parents[2] / "main/boards/mundo3ddm-miguel"
        src = r'''
#include "miguel_motion.h"
#include <cassert>
using namespace miguel_motion;
int main() {
    Detector d;
    const Sample up{0,1,0,0,0,0}, down{0,0,1,0,0,0}, side{1,0,0,0,0,0};
    assert(d.Update(up,0)==Event::None);
    assert(d.Update(up,800)==Event::None);
    assert(d.Update(up,5000)==Event::None);
    assert(d.Update(down,5100)==Event::None);
    assert(d.Update(down,5800)==Event::None);
    assert(d.Update(down,5900)==Event::Sleep);
    assert(d.Update(down,6900)==Event::None);
    assert(d.Update(up,7000)==Event::None);
    assert(d.Update(up,7800)==Event::Wake);
    assert(d.Update(side,8000)==Event::None);
    assert(d.Update(side,8800)==Event::Surprise);
    assert(d.Update(up,9000)==Event::None);
    assert(d.Update(up,9800)==Event::None);
    Sample shake{0,1,0,200,0,0};
    assert(d.Update(shake,13000)==Event::None);
    assert(d.Update(shake,13020)==Event::None);
    assert(d.Update(shake,13040)==Event::Confused);
    Sample soft{0,1,0,60,0,0};
    for (unsigned i=0;i<7;i++) assert(d.Update(soft,16000+i*20)==Event::None);
    assert(d.Update(soft,16140)==Event::Happy);
    assert(d.Update(down,18000)==Event::None);
    d.MissingSample();
    assert(d.Update(down,19000)==Event::None);
    assert(d.Update(down,19800)==Event::Sleep);
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            p = pathlib.Path(tmp)
            (p/"motion.cc").write_text(src, encoding="utf-8")
            subprocess.run([compiler,"-std=c++17","-Wall","-Wextra","-Werror","-I",str(header),str(p/"motion.cc"),"-o",str(p/"motion")],check=True)
            subprocess.run([str(p/"motion")],check=True)
