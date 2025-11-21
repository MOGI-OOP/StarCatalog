#pragma once


typedef struct starData
{
	int BscId;
	char starId[16];
	char historicName[32];
	int HdId;
	double RA;
	double Dec;
	double brightV;

} STARDATA_TYPE;


class CBrightStarCatalog
{
public :
	CBrightStarCatalog();
	~CBrightStarCatalog();

	void InitData();

	int AddStar(STARDATA_TYPE* pStar);

	int ReadTxtFile(char* pFileName);

	STARDATA_TYPE*	m_pStars;
	int				m_nStars;
	int				m_nStarRecords;
	int				m_growBy;

};

