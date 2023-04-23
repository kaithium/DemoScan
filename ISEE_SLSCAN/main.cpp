#include "ISEE_SLSCAN.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	ISEE_SLSCAN w;
	w.show();
	return a.exec();
}
