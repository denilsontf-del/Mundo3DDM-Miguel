import pathlib
import shutil
import subprocess
import tempfile
import unittest

class MiguelClockTest(unittest.TestCase):
    def test_schedule_styles_and_night(self):
        compiler = shutil.which("g++")
        if not compiler:
            self.skipTest("requires g++")
        header = pathlib.Path(__file__).resolve().parents[2] / "main/boards/mundo3ddm-miguel"
        cpp = r'''
#include "miguel_clock_policy.h"
#include <cassert>
using namespace miguel_clock;
int main() {
    assert(Night(21,21,6) && Night(0,21,6) && !Night(6,21,6));
    assert(Night(13,12,18) && !Night(18,12,18));
    assert(!Night(5,6,6));
    assert(ValidStyle(9,Style::NeonBlue)==Style::NeonBlue);
    assert(ValidStyle(3,Style::NeonBlue)==Style::BlackWhite);
    Schedule s;
    assert(!s.Update(0,true,true));
    assert(!s.Update(299999,true,true));
    assert(!s.Update(300000,false,true));
    assert(!s.Update(300001,true,false));
    assert(s.Update(300002,true,true));
    assert(s.Update(310001,true,true));
    assert(!s.Update(310002,true,true));
    assert(s.Update(600002,true,true));
    assert(!s.Update(600003,false,true));
    assert(!s.Update(600004,true,true));
    Schedule wrap;
    const uint32_t start=0xfffffff0u;
    assert(!wrap.Update(start,true,true));
    assert(wrap.Update(start+300000u,true,true));
    assert(!wrap.Update(start+310000u,true,true));
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            p = pathlib.Path(tmp)
            (p/"clock.cc").write_text(cpp,encoding="utf-8")
            subprocess.run([compiler,"-std=c++17","-Wall","-Wextra","-Werror","-I",str(header),str(p/"clock.cc"),"-o",str(p/"clock")],check=True)
            subprocess.run([str(p/"clock")],check=True)
