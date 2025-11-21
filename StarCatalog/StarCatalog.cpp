// StarCatalog.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include "..\..\MenuTest\MenuTest\_ProgramMenu.h"
#include "..\..\MenuTest\MenuTest\_InputUtils.h"
#include "BrightStarCatalog.h"


CProgramMenu mainMenu;
CBrightStarCatalog csillagok;


// adatok megjelenítése
int DataDisplay()
{
	int i, ch0 = 0;

	SetColor(0, 15);
	system("cls");
	printf("\nAdat megjelenites\n\n");
	printf("\n\nAz adatok száma jelenleg: %d\n", csillagok.m_nStars);
	if (csillagok.m_nStars > 0) {
		for (i = 0; i < csillagok.m_nStars; i++) {
			printf("%d. csillag: \tBscId: %4d \t%s\t%s\tHD %d\tRa:%8.4lf\tDec:%9.4lf\tVisMg:%6.2lf\n ",
				i, csillagok.m_pStars[i].BscId, csillagok.m_pStars[i].starId, csillagok.m_pStars[i].historicName, csillagok.m_pStars[i].HdId, csillagok.m_pStars[i].RA, csillagok.m_pStars[i].Dec, csillagok.m_pStars[i].brightV);
			if ((i % 10 == 9) || (i == csillagok.m_nStars - 1)) {
				ch0 = _getch();
				if (ch0 == 'x') return 0;
			}

		}
		return 0;
	}
	else {
		printf("\nNincs adat!");
		ch0 = _getch();
		return -1;
	}
}

int ReadTxt()
{
	char pFN[256];
	int result, chw;

	SetColor(0, 15);
	system("cls");
	printf("\n\katalógus szövegfájl megadása\n\n");
	printf("Írja be a fájl nevét: ");
	result = InputStr(pFN, 256);
	if (result == 0) strcpy_s(pFN, 256, "c:\\t\\bsc5.txt");
	result = csillagok.ReadTxtFile(pFN);
	if (result < 0) {
		printf("\nHiba a fájl megadásakor!\n");
	}
	else printf("\n%d Csillag beolvasva!\n", csillagok.m_nStars);

	chw = _getch();
	return 0;
}

int SearchName()
{
	int result, ch;
	char pName[32];

	system("cls");
	printf("\n\nCsillagnév keresés\n\n");
	printf("Írjon be egy nevet: ");
	result = InputStr(pName, 32);
	ch = _getch();


	return 0;
}



int main()
{
	char str[32], ch;
	int result, menuSelected = -1;

	system("cls");
	mainMenu.AddTitle("Program menü");
	mainMenu.AddMenuItem("Adat törlés");
	mainMenu.AddMenuItem("Adat megjelenítés");
	mainMenu.AddMenuItem("TXT fájl olvasás");
	mainMenu.AddMenuItem("Bináris fájl írása");
	mainMenu.AddMenuItem("Bináris fájl olvasása");
	mainMenu.AddMenuItem("Csillagnév keresés");
	mainMenu.AddMenuItem("Kilépés", 0);

	do {
		SetColor(14, 1);
		menuSelected = mainMenu.ShowMenu();
		switch (menuSelected) {
		case 1: csillagok.InitData();
			break;
		case 2: DataDisplay();
			break;
		case 3: ReadTxt();
			break;
		case 4: SetColor(1, 14);
			break;
		case 5:	break;
		case 6: SearchName();
				break;

		}

	} while (menuSelected != 0);

	system("cls");

}
