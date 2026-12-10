/**************************************************/
/* Game: SuperTux (0.1.3)                         */
/* Additional Programing: Fernando D. S.          */
/* https://linktr.ee/suikazeraider                */
/**************************************************/

// Includes.
#include "defines.h"
#if defined(_WIN32) || defined(_WIN64)
	#include <windows.h>
#elif defined(__LINUX__)
	#include <iostream>
	#include <clocale>
	#include <cstdlib>
	#include <stdlib.h>
#elif defined(__DREAMCAST__)
	#include <stdio.h>
	#include <dc/flashrom.h>
	#include <stdlib.h>
#endif
#include <algorithm>
#include <vector>
#include <string>
#include <string.h>
#include <strings.h>
#include <iconv.h>
#include "gamelocale.h"
#include "high_scores.h"
#include "worldmap.h"

// Defines.
#define DEFAULGAMETEXTS GAMETEXTS_EN_GB
#define DEFAULTLEVELEDITORTEXT &LEVELEDITORTEXT_EN_GB

/**************************************************/
/* Game Texts.                                    */
/**************************************************/
#include "locale/locale_original.h"
#include "locale/locale_en_gb.h"
#include "locale/locale_es_es.h"
//#include "locale/locale_es_419.h"
//#include "locale/locale_es_ar.h"
#include "locale/locale_es_epa.h"
//#include "locale/locale_ca_es.h"
//#include "locale/locale_vlca_es.h"
//#include "locale/locale_ca_bae.h"
#include "locale/locale_gl_es.h"
//#include "locale/locale_eu_es.h"
//#include "locale/locale_ast_es.h"
//#include "locale/locale_ast_leo.h"
//#include "locale/locale_an_es.h"
//#include "locale/locale_oc_es.h"
//#include "locale/locale_mxi_001.h"
//#include "locale/locale_mxi_mod.h"

/**************************************************/
/* Variables.                                     */
/**************************************************/
int localeid = 0;
const char **GAMETEXTS = DEFAULGAMETEXTS;
#ifndef NOLEVELEDITOR
const std::vector<std::vector<const char*>> *LEVELEDITORTEXT =
	DEFAULTLEVELEDITORTEXT;
#endif

/**************************************************/
/* Game Texts List.                               */
/**************************************************/
const char **GAMETEXTSLIST[NUM_LOCALEID] =
{
	GAMETEXTS_EN_GB,
	GAMETEXTS_ES_ES,
	//GAMETEXTS_ES_419,
	//GAMETEXTS_ES_AR,
	GAMETEXTS_ES_EPA,
	//GAMETEXTS_CA_ES,
	//GAMETEXTS_VLCA_ES,
	//GAMETEXTS_CA_BAE,
	GAMETEXTS_GL_ES,
	//GAMETEXTS_EU_ES,
	//GAMETEXTS_AST_ES,
	//GAMETEXTS_AST_LEO,
	//GAMETEXTS_AN_ES,
	//GAMETEXTS_OC_ES,
	//GAMETEXTS_MXI_001,
	//GAMETEXTS_MXI_MOD,
};

#ifndef NOLEVELEDITOR
/**************************************************/
/* Level Editor Texts List.                       */
/**************************************************/
const std::vector<std::vector<const char*>> *LEVELEDITORTEXTLIST[NUM_LOCALEID] =
{
	&LEVELEDITORTEXT_EN_GB,
	&LEVELEDITORTEXT_ES_ES,
	//&LEVELEDITORTEXT_ES_419,
	//&LEVELEDITORTEXT_ES_AR,
	&LEVELEDITORTEXT_ES_EPA,
	//&LEVELEDITORTEXT_CA_ES,
	//&LEVELEDITORTEXT_VLCA_ES,
	//&LEVELEDITORTEXT_CA_BAE,
	&LEVELEDITORTEXT_GL_ES,
	//&LEVELEDITORTEXT_EU_ES,
	//&LEVELEDITORTEXT_AST_ES,
	//&LEVELEDITORTEXT_AST_LEO,
	//&LEVELEDITORTEXT_AN_ES,
	//&LEVELEDITORTEXT_OC_ES,
	//&LEVELEDITORTEXT_MXI_001,
	//&LEVELEDITORTEXT_MXI_MOD,
};
#endif

/**************************************************/
/* Locale List Names:                             */
/* Showed In Language Selector.                   */
/**************************************************/
const char *LOCALELISTNAME[NUM_LOCALEID] =
{
	"English",
	"Castellano",
	//"Español latino",
	//"Español argentino",
	"Andalûh",
	//"Català",
	//"Valencià",
	//"Català balear",
	"Galego",
	//"Euskara",
	//"Asturianu",
	//"Llionés",
	//"Aragonés",
	//"Aranés",
	//"Motzárabi medievál", // Andalutzí medievál.
	//"Moçárabi modernu", // Andaluçí modernu.
};

#ifdef __DREAMCAST__
/**************************************************/
/* Get System Locale: Dreamcast.                  */
/* Languages: JAPANESE, ENGLISH, GERMAN, FRENCH,  */
/*  SPANISH, ITALIAN.                             */
/**************************************************/
void getsystemlocale(void)
{
	flashrom_syscfg_t sysconfig;

	localeid = LOCALEID_EN_GB;
	if(flashrom_get_syscfg(&sysconfig) == 0)
	{
		switch(sysconfig.language)
		{
			case FLASHROM_LANG_SPANISH:
				localeid = LOCALEID_ES_ES;
				break;
		}
	}
}
/**************************************************/
/* Get System Locale: PlayStation 2.              */
/* Languages: JAPANESE, ENGLISH, FRENCH, SPANISH, */
/*  GERMAN, ITALIAN, DUTCH, PORTUGUESE, RUSSIAN,  */
/*  KOREAN, TRAD_CHINESE, SIMPL_CHINESE.          */
/**************************************************/
// LANGUAGE_JAPANESE
#else
/**************************************************/
/* Get System Locale: Windows, Linux, etc.        */
/**************************************************/
void getsystemlocale(void)
{
	// Variables.
	int i, j, k, len;
	char code_parts[MAX_LOCALE_CODE_PART_NUM][MAX_LOCALE_CODE_PART_LEN];
	char tmp_char;
#if defined(_WIN32) || defined(_WIN64)
	wchar_t wchar_array[MAX_LOCALE_CODE_FULL_LEN];
#elif defined(__LINUX__)
	const char *locale_name;
#endif

	// Default Locale ID.
	localeid = LOCALEID_EN_GB;

	// Get System ID.
#if defined(_WIN32) || defined(_WIN64)
	if(GetUserDefaultLocaleName(wchar_array,MAX_LOCALE_CODE_FULL_LEN))
	{
		len = wcslen(wchar_array);
#elif defined(__LINUX__)
	locale_name = std::setlocale(LC_MESSAGES, "");
	if(locale_name)
	{
		len = strlen(locale_name);
#endif
		// Set Code Parts as '\0'
		for(i=0; i<MAX_LOCALE_CODE_PART_NUM; i++)
			code_parts[i][0] = '\0';

		for(i=0,j=0,k=0; i!=len; i++)
		{
#if defined(_WIN32) || defined(_WIN64)
			tmp_char = (char)wchar_array[i];
			if(tmp_char == '-')
#elif defined(__LINUX__)
			tmp_char = locale_name[i];
			if(tmp_char == '_' || tmp_char == '-' || tmp_char == '@')
#endif
			{
				if(j<MAX_LOCALE_CODE_PART_NUM & k<MAX_LOCALE_CODE_PART_LEN)
					code_parts[j][k] = '\0';
				j++;
				k = 0;
			}
			else
			{
				if(j<MAX_LOCALE_CODE_PART_NUM & k<MAX_LOCALE_CODE_PART_LEN)
					code_parts[j][k++] = tolower(tmp_char);
			}
		}

		// Fix Last Part.
		if(j < MAX_LOCALE_CODE_PART_NUM & k<MAX_LOCALE_CODE_PART_LEN)
			code_parts[j][k] = '\0';

		// Select Internal Texts from System Locale.
		if(!strcmp(code_parts[0],"es"))
		{
			/*if(searchsublangincodeparts(code_parts, "es"))*/
				localeid = LOCALEID_ES_ES;
			/*else if(searchsublangincodeparts(code_parts, "ar") ||
				searchsublangincodeparts(code_parts, "uy"))
				localeid = LOCALEID_ES_AR;*/
			/*else
				localeid = LOCALEID_ES_419;*/
		}
		/*else if(!strcmp(code_parts[0],"ca"))
		{
			if(searchsublangincodeparts(code_parts, "valencia"))
				localeid = LOCALEID_VLCA_ES;
			else
				localeid = LOCALEID_CA_ES;
		}*/
		else if(!strcmp(code_parts[0],"gl"))
		{
			localeid = LOCALEID_GL_ES;
		}
		/*else if(!strcmp(code_parts[0],"ast"))
		{
			localeid = LOCALEID_AST_ES;
		}*/
		/*else if(!strcmp(code_parts[0],"an"))
		{
			localeid = LOCALEID_AN_ES;
		}*/
		/*else if(!strcmp(code_parts[0],"mxi"))
		{
			localeid = LOCALEID_MXI_MOD;
		}*/
	}
}

/**************************************************/
/* Search Sublanguage In Code Parts:              */
/* Windows, Linux, etc.                           */
/**************************************************/
bool searchsublangincodeparts(char code_parts[][MAX_LOCALE_CODE_PART_LEN], const char *sublang)
{
	int i;
	if(MAX_LOCALE_CODE_PART_NUM > 1)
	{
		for(i = 1; i < MAX_LOCALE_CODE_PART_NUM; i++)
		{
			if(!strcmp(code_parts[i], sublang))
				return true;
		}
	}
	return false;
}
#endif

/**************************************************/
/* Change Locale Texts:                           */
/* Using The 'localeid' Variable.                 */
/**************************************************/
void changelocaletexts(void)
{
#ifndef OPTIMIZE
	bool replace_grandma = false;
	if(!strcmp(hs_name.c_str(), getgametext(TXTID_SCOREGRANDMA)))
		replace_grandma = true;
#endif

	if(localeid < NUM_LOCALEID)
	{
		GAMETEXTS = GAMETEXTSLIST[localeid];
#ifndef NOLEVELEDITOR
		LEVELEDITORTEXT = LEVELEDITORTEXTLIST[localeid];
#endif
	}
	else
	{
		GAMETEXTS = DEFAULGAMETEXTS;
#ifndef NOLEVELEDITOR
		LEVELEDITORTEXT = DEFAULTLEVELEDITORTEXT;
#endif
	}

#ifndef OPTIMIZE
	if(replace_grandma)
		hs_name = getgametext(TXTID_SCOREGRANDMA);
#endif
}

/**************************************************/
/* Search Locale ID: Using The Locale Code.       */
/**************************************************/
void searchlocaleid(const char* code)
{
	int i;
	localeid = 0;
	for(i=0; i!=NUM_LOCALEID; i++)
	{
		if(GAMETEXTSLIST[i][TXTID_FILELOCALEID] != NULL)
		{
#if defined(_WIN32) || defined(_WIN64)
			if(!_stricmp(GAMETEXTSLIST[i][TXTID_FILELOCALEID],code))
#else
			if(!strcasecmp(GAMETEXTSLIST[i][TXTID_FILELOCALEID],code))
#endif
			{
				localeid = i;
				return;
			}
		}
	}
}

/**************************************************/
/* Search Level Name.                             */
/**************************************************/
int searchlevelname(const char* text)
{
	int i;
	for(i=0; i<NUM_ORIGINALLEVELNAMES; i++)
		if(!strcmp(ORIGINALLEVELNAMES[i], text))
			return i;
	return -1;
}

/**************************************************/
/* Search Message Name.                           */
/**************************************************/
int searchmessagename(const char* text)
{
	int i;
	for(i=0; i<NUM_ORIGINALMESSAGENAMES; i++)
		if(!strcmp(ORIGINALMESSAGENAMES[i], text))
			return i;
	return -1;
}

/**************************************************/
/* Search Teleport Name.                          */
/**************************************************/
int searchteleportname(const char* text)
{
	int i;
	for(i=0; i<NUM_ORIGINALTELEPORTNAMES; i++)
		if(!strcmp(ORIGINALTELEPORTNAMES[i], text))
			return i;
	return -1;
}

/**************************************************/
/* Search Sublevel Title.                         */
/**************************************************/
int searchsubleveltitle(const char* text)
{
	int i;
	for(i=0; i<NUM_ORIGINALSUBLEVEL; i++)
		if(!strcmp(ORIGINALSUBLEVELTITLE[i], text))
			return i;
	return -1;
}

/**************************************************/
/* Fill Language Menu Item:                       */
/* With All The Available Locales.                */
/**************************************************/
void filllanguagemenuitem(MenuItem& language)
{
	int i;
	for(i=0; i!=NUM_LOCALEID; i++)
		string_list_add_item(language.list, LOCALELISTNAME[i]);
	if(localeid<NUM_LOCALEID)
		language.list->active_item = localeid;
}

/**************************************************/
/* Get Game Text: From The Numeric ID.            */
/**************************************************/
const char* getgametext(int id)
{
	if(id < 0 || id >= NUM_TEXTID)
		return "";

	if(GAMETEXTS[id] == NULL)
		return "";
	else
		return GAMETEXTS[id];
}

#ifndef NOLEVELEDITOR
/**************************************************/
/* Get Level Editor Help Number Of Pages.         */
/**************************************************/
int getleveleditornumpages(void)
{
	return LEVELEDITORTEXT->size();
}

/**************************************************/
/* Get Level Editor Help Number Of Lines          */
/* In A Page.                                     */
/**************************************************/
int getleveleditornumlines(int page)
{
	if(page < getleveleditornumpages())
	{
		return (*LEVELEDITORTEXT)[page].size();
	}
	return 0;
}

/**************************************************/
/* Get Level Editor Help Text                     */
/**************************************************/
const char* getleveleditortext(int page, int line)
{
	int sizeline;

	if(page < getleveleditornumpages())
	{
		sizeline = (*LEVELEDITORTEXT)[page].size();
		if(line < sizeline)
			return (*LEVELEDITORTEXT)[page][line];
	}
	return "";
}

/**************************************************/
/* Get Particle Name.                             */
/**************************************************/
const char* getparticlename(int id)
{
	if(id >=0 & id < NUM_ORIGINALPARTICLENAMES)
		return ORIGINALPARTICLENAMES[id];
	return "";
}

/**************************************************/
/* Get Particle ID.                               */
/**************************************************/
int getparticleid(const char *text)
{
	int i;
	for(i=0; i<NUM_ORIGINALPARTICLENAMES; i++)
		if(!strcmp(ORIGINALPARTICLENAMES[i],text))
			return i;
	return 0;
}
#endif

/**************************************************/
/* Get Title Group Name.                          */
/**************************************************/
const char* gettilegroupname(const char *text)
{
#ifndef NOLEVELEDITOR
	int i;
	for(i=0; i!=NUM_ORIGINALTILEGROUPNAMES; i++)
		if(!strcmp(ORIGINALTILEMAPNAMES[i],text))
			return getgametext(TXTID_TGSNOW + i);
#endif
	return text;
}

/**************************************************/
/* Get SDKL (Keyboard Key) Name.                  */
/**************************************************/
const char* getsdklname(SDLKey key)
{
	static std::string result = "";
	switch(key)
	{
#ifndef NOLEVELEDITOR
		case SDLK_RIGHT: result = getgametext(TXTID_KEYRIGHT); break;
		case SDLK_LEFT: result = getgametext(TXTID_KEYLEFT); break;
		case SDLK_PAGEUP: result = getgametext(TXTID_KEYPAGEUP); break;
		case SDLK_PAGEDOWN: result = getgametext(TXTID_KEYPAGEDOWN); break;
		case SDLK_DELETE: result = getgametext(TXTID_KEYDELETE); break;
#endif
		default: result = SDL_GetKeyName(key);
			std::transform(result.begin(), result.end(), result.begin(),
				[](unsigned char c) { return std::toupper(c); });
			break;
	}
	return result.c_str();
}

/**************************************************/
/* Convert Text To UTF-8 Encoding.                */
/**************************************************/
wchar_t* convertutf8text(const char *text)
{
#if defined(_WIN32) || defined(_WIN64)
	// Variables.
	int len;
	wchar_t *result;

	// Conversion.
	len = MultiByteToWideChar(CP_UTF8, 0, text, -1, nullptr, 0);
	result = new wchar_t[len];
	MultiByteToWideChar(CP_UTF8, 0, text, -1, result, len);
#elif defined(__DREAMCAST__)
	wchar_t *result;
	int i, len;
	len = strlen(text);
	result = new wchar_t[len+1];
	for(i=0; i != len; i++)
		result[i] = text[i];
	result[i] = 0;
#else
	// Variables.
	wchar_t *result = nullptr;
	size_t len_in, len_out;
	char *text_in, *text_out;
	iconv_t converter;

	// Init.
	converter = iconv_open("WCHAR_T", "UTF-8");
	len_in = strlen(text);
	len_out = (len_in + 1) * sizeof(wchar_t);
	text_in = (char*)text;
	result = (wchar_t*)malloc(len_out);
	text_out = (char*)result;

	// Conversion.
	iconv(converter, &text_in, &len_in, &text_out, &len_out);
	len_out = len_out / sizeof(wchar_t);
	if (len_in == 0)
		*(wchar_t*)text_out = L'\0';
	iconv_close(converter);
#endif
	// Return.
	return result;
}

/**************************************************/
/* Get Length From A Text In UTF-8 Encoding.      */
/**************************************************/
int getutf8len(const char *text)
{
#if defined(_WIN32) || defined(_WIN64)
	return MultiByteToWideChar(CP_UTF8, 0, text, -1, nullptr, 0);
#else
	wchar_t *result = convertutf8text(text);
	int len = wcslen(result);
	free(result);
	return len;
#endif
}
