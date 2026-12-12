import pathlib, shutil, subprocess, tempfile, unittest
class MiguelWakePolicyTest(unittest.TestCase):
    def test_exact_label(self):
        compiler=shutil.which("g++")
        if not compiler: self.skipTest("requires g++")
        inc=pathlib.Path(__file__).resolve().parents[2]/"main/boards/mundo3ddm-miguel"
        src=r'''
#include "miguel_wake_policy.h"
using namespace miguel_wake;
static_assert(AcceptLabel("Oi, Miguelito"));
static_assert(!AcceptLabel("Miguel"));
static_assert(!AcceptLabel("Miguelito"));
static_assert(!AcceptLabel("Oi, Miguel"));
static_assert(!AcceptLabel("Hi ESP"));
static_assert(!AcceptLabel(""));
int main(){}
'''
        with tempfile.TemporaryDirectory() as d:
            p=pathlib.Path(d)
            (p/"t.cc").write_text(src,encoding="utf-8")
            subprocess.run([compiler,"-std=c++17","-Wall","-Wextra","-Werror","-I",str(inc),str(p/"t.cc"),"-o",str(p/"t")],check=True)
            subprocess.run([str(p/"t")],check=True)
