import pathlib, shutil, subprocess, tempfile, unittest
class MiguelSpeechTest(unittest.TestCase):
    def test_call_and_birthday(self):
        compiler=shutil.which("g++")
        if not compiler: self.skipTest("requires g++")
        inc=pathlib.Path(__file__).resolve().parents[2]/"main/boards/mundo3ddm-miguel"
        src=r'''
#include "miguel_speech_policy.h"
#include <cassert>
using namespace miguel_speech;
int main(){
 std::tm t{}; t.tm_year=126;t.tm_yday=345;t.tm_mon=11;t.tm_mday=12;t.tm_hour=8;
 assert(ValidBirthday(2,29)&&!ValidBirthday(2,30)&&ValidBirthday(0,0));
 assert(Called(t,false,true,-1)==Kind::None);
 assert(Called(t,true,false,-1)==Kind::None);
 assert(Called(t,true,true,-1)==Kind::Morning);
 int seen=GreetingKey(t);
 assert(Called(t,true,true,seen)==Kind::None);
 t.tm_hour=12;assert(Called(t,true,true,seen)==Kind::Afternoon);
 t.tm_hour=18;seen=GreetingKey(t);
 assert(Called(t,true,true,-1)==Kind::Evening);
 assert(BirthdayDue(t,true,true,12,12,-1));
 assert(!BirthdayDue(t,true,true,12,12,DateKey(t)));
 assert(!BirthdayDue(t,true,true,0,0,-1));
 ++t.tm_yday;++t.tm_mday;t.tm_hour=0;
 assert(Called(t,true,true,seen)==Kind::None);
 t.tm_hour=6;assert(Called(t,true,true,seen)==Kind::Morning);
}
'''
        with tempfile.TemporaryDirectory() as d:
            p=pathlib.Path(d)
            (p/"t.cc").write_text(src,encoding="utf-8")
            subprocess.run([compiler,"-std=c++17","-Wall","-Wextra","-Werror","-I",str(inc),str(p/"t.cc"),"-o",str(p/"t")],check=True)
            subprocess.run([str(p/"t")],check=True)
