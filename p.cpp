#include <QGuiApplication>
#include <QWindow>
#include <QTimer>
#include <QEventLoop>
#include <cstdio>
static void w(int ms=700){QEventLoop l;QTimer::singleShot(ms,&l,&QEventLoop::quit);l.exec();}
int main(int c,char**v){QGuiApplication a(c,v);a.setQuitOnLastWindowClosed(false);
 QWindow keep;keep.resize(300,200);keep.show();
 for(bool useClose:{false,true}){QWindow x;x.resize(400,300);x.show();w();
  x.showMinimized();w();std::printf("minimized: vis=%d states=%d\n",int(x.visibility()),int(x.windowStates()));
  if(useClose)x.close();else x.hide();w();std::printf("%s: vis=%d states=%d\n",useClose?"close":"hide",int(x.visibility()),int(x.windowStates()));
  x.setVisible(true);x.raise();x.requestActivate();w();std::printf("shown again: vis=%d states=%d exposed=%d active=%d\n",int(x.visibility()),int(x.windowStates()),x.isExposed(),x.isActive());std::fflush(stdout);}
}
