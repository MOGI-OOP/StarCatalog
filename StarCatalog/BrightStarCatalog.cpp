#include "BrightStarCatalog.h"
#include "..\..\MenuTest\MenuTest\_InputUtils.h"
#include <conio.h>
#include <stdio.h>

CBrightStarCatalog::CBrightStarCatalog()
{
	m_pStars = nullptr;
	InitData();
	m_growBy = 50;
}


CBrightStarCatalog::~CBrightStarCatalog()
{
	InitData();
}


void CBrightStarCatalog::InitData()
{
	if (m_pStars) delete[] m_pStars;
	m_pStars = nullptr;
	m_nStars = 0;
	m_nStarRecords = 0;
}


int CBrightStarCatalog::AddStar(STARDATA_TYPE* pStar)
{
	STARDATA_TYPE* pTempData;
	int i;

	if (m_nStars == 0) {		// elsö record
		m_pStars = new STARDATA_TYPE[m_growBy];
		m_nStarRecords = m_growBy;
		m_pStars[0] = *pStar;
		m_nStars = 1;
		return 0;
	}
	// további adatok
	if (m_nStars == m_nStarRecords) {			// csináljunk helyet az adatoknak
		pTempData = new STARDATA_TYPE[m_nStarRecords];
		// metsük le az adatokat!
		for (int i = 0; i < m_nStarRecords; i++) pTempData[i] = m_pStars[i];
		delete[]m_pStars;
		m_pStars = m_pStars = new STARDATA_TYPE[m_nStarRecords+m_growBy];
		for (int i = 0; i < m_nStarRecords; i++) m_pStars[i] = pTempData[i];
		m_nStarRecords += m_growBy;
		delete[] pTempData;
	}
	m_pStars[m_nStars] = *pStar;
	m_nStars++;
	return 0;
}


int CBrightStarCatalog::ReadTxtFile(char* pFileName)
{
	FILE* fp;
	char* pChar, pLine[512], pField[256];
	int result, id, nOk = 0;
	STARDATA_TYPE kisCsillag;

	InitData();
	if (FileExists(pFileName) == 0) return -1;

	fopen_s(&fp, pFileName, "r");
	if (fp == NULL) return -2;
	do {
		result = 0;
		pChar = fgets(pLine, 512, fp);
		pLine[511] = 0;						// biztos ami biztos!
		if (pChar != nullptr) {
			result = GetStringFieldInt(pLine,						0, 0x09, &kisCsillag.BscId);
			if (result == 0) result = GetStringField(pLine,			1, kisCsillag.starId, 16, 0x09);
			if (result == 0) result = GetStringField(pLine,			2, kisCsillag.historicName, 32, 0x09);
			if (result == 0) result = GetStringFieldInt(pLine,		3, 0x09, &kisCsillag.HdId);
			if (result == 0) result = GetStringFieldDouble(pLine,	4, 0x09, &kisCsillag.RA);
			if (result == 0) result = GetStringFieldDouble(pLine,	5, 0x09, &kisCsillag.Dec);
			if (result == 0) result = GetStringFieldDouble(pLine,	6, 0x09, &kisCsillag.brightV);
			if (result == 0) {
				AddStar(&kisCsillag);
				nOk++;
			}
		}
	} while (pChar != nullptr);

	return 0;
}
