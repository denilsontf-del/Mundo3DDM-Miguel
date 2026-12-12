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
    assert(!s.Update(300000,true,true));
    assert(!s.Update(900000,true,true));
    s.Request(900001);
    assert(!s.Update(900002,false,true)); // wait until conversation ends
    assert(!s.Update(900003,true,false)); // never fake time
    assert(s.Update(900010,true,true));
    assert(s.Update(910009,true,true));
    assert(!s.Update(910010,true,true));
    assert(!s.Update(1800000,true,true));
    s.SetSleeping(true);
    assert(s.Update(1800001,true,true));
    assert(!s.Update(1800002,false,true));
    assert(s.Update(1800003,true,true));
    s.SetSleeping(false);
    assert(!s.Update(1800004,true,true));
    s.SetPermanent(true);
    assert(s.Update(1800005,true,true));
    assert(!s.Update(1800006,true,false));
    assert(!s.Update(1800007,false,true));
    assert(s.Update(1800008,true,true));
    s.SetSleeping(true);
    s.SetSleeping(false);
    assert(s.Update(1800009,true,true));
    s.SetPermanent(false);
    assert(!s.Update(1800010,true,true));
    s.Request(1800011);
    assert(!s.Update(1860011,true,true)); // stale pending request expires
    Schedule wrap;
    const uint32_t start=0xfffffff0u;
    wrap.Request(start);
    assert(wrap.Update(start+10u,true,true));
    assert(!wrap.Update(start+10010u,true,true));
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            p = pathlib.Path(tmp)
            (p/"clock.cc").write_text(cpp,encoding="utf-8")
            subprocess.run([compiler,"-std=c++17","-Wall","-Wextra","-Werror","-I",str(header),str(p/"clock.cc"),"-o",str(p/"clock")],check=True)
            subprocess.run([str(p/"clock")],check=True)
