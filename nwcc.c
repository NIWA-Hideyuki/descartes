/*
 * nwcc : syntax analysis program copyright (C) 2009 - 2026 H.Niwa
 */

/*
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
using namespace std;

#include "nwcc.h"
#include "nwcclex.h"

static const char*
SafeTok (const char* s)
{
  size_t n = strlen (s);
  size_t i, bs = 0;

  for (i = 0; i < n; i++)
    {
      unsigned char c = (unsigned char) s[i];
      if ((c == '"') || (c == '\n') || (c == '\r'))
	{
	  ErrorStop ("token cannot be emitted into generated C");
	}
    }
  while ((bs < n) && (s[n - 1 - bs] == '\\'))
    {
      bs++;
    }
  if ((bs % 2) == 1)
    {
      ErrorStop ("token ends with an unescaped backslash");
    }
  return s;
}

static const char*
SafeIdent (const char* s)
{
  size_t i;

  if (!((s[0] == '_') ||
	((s[0] >= 'a') && (s[0] <= 'z')) ||
	((s[0] >= 'A') && (s[0] <= 'Z'))))
    {
      ErrorStop ("invalid identifier in grammar");
    }
  for (i = 1; s[i] != 0; i++)
    {
      char c = s[i];
      if (!((c == '_') ||
	    ((c >= 'a') && (c <= 'z')) ||
	    ((c >= 'A') && (c <= 'Z')) ||
	    ((c >= '0') && (c <= '9'))))
	{
	  ErrorStop ("invalid identifier in grammar");
	}
    }
  return s;
}

const char *InputSuffix = "n";
const char *OutputSuffix = "c";
int
NwccMain () 
{
  int Nwcc (void);
  ErrorFlg = Nwcc ();
  if (ErrorFlg)
    ErrorStop (MESG);
  return 0;
}
int
Nwcc () 
{
  fprintf (pr, "#include <stdio.h>\n");
  fprintf (pr, "#include <ctype.h>\n");
  fprintf (pr, "#include <string.h>\n");
  fprintf (pr, "#include <stdlib.h>\n");
  fprintf (pr, "#include <iostream>\n");
  fprintf (pr, "#include <fstream>\n");
  fprintf (pr, "#include <string>\n");
  fprintf (pr, "#include <vector>\n");
  fprintf (pr, "#include <map>\n");
  fprintf (pr, "using namespace std;\n");
  fprintf (pr, "#include \"nwcc.h\"\n");
  fprintf (pr, "#include \"nwcclex.h\"\n");
  ErrorFlg = 0;
  MESG = NULL;
  
  do
    {
      long chktell1, chktell2;
      chktell1 = FilePointSave ();
      int Action (void);
      ErrorFlg = Action ();
      MESG = "Action is missing ";
      if (ErrorFlg)
	{
	}
      if (!ErrorFlg)
	{
	}
      chktell2 = FilePointSave ();
      if ((chktell1 == chktell2) && !ErrorFlg)
	ErrorStop ("endless loop occured");
    }
  while (!ErrorFlg);
  ErrorFlg = 0;
  MESG = NULL;
  if (!ErrorFlg)
    {
      ErrorFlg = COMP ("Suffix");
      MESG = "\"Suffix\" is missing ";
      if (ErrorFlg)
	{
	}
      if (!ErrorFlg)
	{
	  int WRD (void);
	  ErrorFlg = WRD ();
	  MESG = "WRD is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  fprintf (pr, "const char* InputSuffix=\"%s\";\n", SafeTok (TOKEN));
	  ErrorFlg = COMP (",");
	  MESG = "\",\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  int WRD (void);
	  ErrorFlg = WRD ();
	  MESG = "WRD is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  fprintf (pr, "const char* OutputSuffix=\"%s\";\n", SafeTok (TOKEN));
	  ErrorFlg = COMP (";");
	  MESG = "\";\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  ErrorFlg = COMP ("Syntax");
	  MESG = "\"Syntax\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  fprintf (pr, "int NwccMain()\n{\n");
	  
	  do
	    {
	      long chktell1, chktell2;
	      chktell1 = FilePointSave ();
	      int Action (void);
	      ErrorFlg = Action ();
	      MESG = "Action is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	      chktell2 = FilePointSave ();
	      if ((chktell1 == chktell2) && !ErrorFlg)
		ErrorStop ("endless loop occured");
	    }
	  while (!ErrorFlg);
	  ErrorFlg = 0;
	  MESG = NULL;
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  int ID (void);
	  ErrorFlg = ID ();
	  MESG = "ID is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  
	  do
	    {
	      long chktell1, chktell2;
	      chktell1 = FilePointSave ();
	      int Action (void);
	      ErrorFlg = Action ();
	      MESG = "Action is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	      chktell2 = FilePointSave ();
	      if ((chktell1 == chktell2) && !ErrorFlg)
		ErrorStop ("endless loop occured");
	    }
	  while (!ErrorFlg);
	  ErrorFlg = 0;
	  MESG = NULL;
	  if (ErrorFlg)
	    ErrorStop (MESG);
	  fprintf (pr, "int %s(void);\n", SafeIdent (TOKEN));
	  fprintf (pr, "ErrorFlg=%s();\n", SafeIdent (TOKEN));
	  fprintf (pr, "if(ErrorFlg) ErrorStop(MESG);\n");
	  fprintf (pr, "return 0;\n");
	  fprintf (pr, "}\n\n");
	  ErrorFlg = COMP (";");
	  MESG = "\";\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    ErrorStop (MESG);
	}
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  int NotEof (void);
	  ErrorFlg = NotEof ();
	  MESG = "NotEof is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (!ErrorFlg)
	    {
	      int Expression (void);
	      ErrorFlg = Expression ();
	      MESG = "Expression is missing ";
	      if (ErrorFlg)
		{
		}
	      if (ErrorFlg)
		ErrorStop (MESG);
	    }
	  chktell2 = FilePointSave ();
	  if ((chktell1 == chktell2) && !ErrorFlg)
	    ErrorStop ("endless loop occured");
	}
      while (!ErrorFlg);
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
      int Eof (void);
      ErrorFlg = Eof ();
      MESG = "Eof is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
    }
  return ErrorFlg;
}
int
Expression () 
{
  ErrorFlg = 0;
  MESG = NULL;
  int ID (void);
  ErrorFlg = ID ();
  MESG = "ID is missing ";
  if (ErrorFlg)
    {
    }
  if (!ErrorFlg)
    {
      
      {
	fprintf (pr, "int %s(void)\n", SafeIdent (TOKEN));
	fprintf (pr, "{\n");
	ErrorFlg = COMP ("=");
	MESG = "\"=\" is missing ";
	if (ErrorFlg)
	  {
	  }
	if (ErrorFlg)
	  ErrorStop (MESG);
	
	do
	  {
	    long chktell1, chktell2;
	    chktell1 = FilePointSave ();
	    int Action (void);
	    ErrorFlg = Action ();
	    MESG = "Action is missing ";
	    if (ErrorFlg)
	      {
	      }
	    if (!ErrorFlg)
	      {
	      }
	    chktell2 = FilePointSave ();
	    if ((chktell1 == chktell2) && !ErrorFlg)
	      ErrorStop ("endless loop occured");
	  }
	while (!ErrorFlg);
	ErrorFlg = 0;
	MESG = NULL;
	if (ErrorFlg)
	  ErrorStop (MESG);
	fprintf (pr, "ErrorFlg = 0;\nMESG=NULL;\n");
	int Term (void);
	ErrorFlg = Term ();
	MESG = "Term is missing ";
	if (ErrorFlg)
	  {
	  }
	if (!ErrorFlg)
	  {
	  }
	ErrorFlg = 0;
	MESG = NULL;
	if (ErrorFlg)
	  ErrorStop (MESG);
	ErrorFlg = COMP (";");
	MESG = "\";\" is missing ";
	if (ErrorFlg)
	  {
	  }
	if (ErrorFlg)
	  ErrorStop (MESG);
	fprintf (pr, "return ErrorFlg;\n");
	fprintf (pr, "}\n\n");
      }
    }
  return ErrorFlg;
}
int
ErrMESG () 
{
  ErrorFlg = 0;
  MESG = NULL;
  ErrorFlg = COMP ("!");
  MESG = "\"!\" is missing ";
  if (ErrorFlg)
    {
    }
  if (!ErrorFlg)
    {
      int STRINGS (void);
      ErrorFlg = STRINGS ();
      MESG = "STRINGS is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
      fprintf (pr, "MESG=\"%s\";\n", SafeTok (TOKEN));
    }
  return ErrorFlg;
}
int
ErrAction () 
{
  
  {
    ErrorFlg = 0;
    MESG = NULL;
    ErrorFlg = COMP ("</!");
    MESG = "\"</!\" is missing ";
    if (ErrorFlg)
      {
      }
    if (!ErrorFlg)
      {
	fprintf (pr, "{\n");
	UNTIL ("/>");
	if (ErrorFlg)
	  ErrorStop (MESG);
	fprintf (pr, "\n}\n");
      }
  }
  return ErrorFlg;
}
int
Action () 
{
  
  {
    ErrorFlg = 0;
    MESG = NULL;
    ErrorFlg = COMP ("</");
    MESG = "\"</\" is missing ";
    if (ErrorFlg)
      {
      }
    if (!ErrorFlg)
      {
	UNTIL ("/>");
	if (ErrorFlg)
	  ErrorStop (MESG);
	fprintf (pr, "\n");
      }
  }
  return ErrorFlg;
}
int
Term () 
{
  ErrorFlg = 0;
  MESG = NULL;
  int FactorS (void);
  ErrorFlg = FactorS ();
  MESG = "FactorS is missing ";
  if (ErrorFlg)
    {
    }
  if (!ErrorFlg)
    {
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  ErrorFlg = COMP ("|");
	  MESG = "\"|\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (!ErrorFlg)
	    {
	      fprintf (pr, "if(ErrorFlg){\n");
	      int FactorS (void);
	      ErrorFlg = FactorS ();
	      MESG = "FactorS is missing ";
	      if (ErrorFlg)
		{
		}
	      if (ErrorFlg)
		ErrorStop (MESG);
	      fprintf (pr, "}\n");
	    }
	  chktell2 = FilePointSave ();
	  if ((chktell1 == chktell2) && !ErrorFlg)
	    ErrorStop ("endless loop occured");
	}
      while (!ErrorFlg);
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
    }
  return ErrorFlg;
}
int
FactorS () 
{
  ErrorFlg = 0;
  MESG = NULL;
  
  {
    int nloop = 0;
    
    do
      {
	long chktell1, chktell2;
	chktell1 = FilePointSave ();
	int Factor (void);
	ErrorFlg = Factor ();
	MESG = "Factor is missing ";
	if (ErrorFlg)
	  {
	  }
	if (!ErrorFlg)
	  {
	  }
	if (ErrorFlg)
	  {
	    int Action (void);
	    ErrorFlg = Action ();
	    MESG = "Action is missing ";
	    if (ErrorFlg)
	      {
	      }
	    if (!ErrorFlg)
	      {
		fprintf (pr, "ErrorFlg = 0;MESG=NULL;\n\n");
	      }
	  }
	if (!ErrorFlg)
	  nloop++;
      }
    while (0);
  }
  if (!ErrorFlg)
    {
      fprintf (pr, "if(!ErrorFlg){\n");
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  int Factor (void);
	  ErrorFlg = Factor ();
	  MESG = "Factor is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (!ErrorFlg)
	    {
	      fprintf (pr, "if(ErrorFlg) ErrorStop(MESG);\n");
	    }
	  if (ErrorFlg)
	    {
	      int Action (void);
	      ErrorFlg = Action ();
	      MESG = "Action is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	    }
	  chktell2 = FilePointSave ();
	  if ((chktell1 == chktell2) && !ErrorFlg)
	    ErrorStop ("endless loop occured");
	}
      while (!ErrorFlg);
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
      fprintf (pr, "}\n");
    }
  return ErrorFlg;
}
int
Factor () 
{
  
  {
    long tellsave;
    tellsave = FilePointSave ();
    ErrorFlg = 0;
    MESG = NULL;
    
    {
      int nloop = 0;
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  ErrorFlg = COMP ("UNTIL");
	  MESG = "\"UNTIL\" is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (!ErrorFlg)
	    {
	      ErrorFlg = COMP ("(");
	      MESG = "\"(\" is missing ";
	      if (ErrorFlg)
		{
		}
	      if (ErrorFlg)
		ErrorStop (MESG);
	      int STRINGS (void);
	      ErrorFlg = STRINGS ();
	      MESG = "STRINGS is missing ";
	      if (ErrorFlg)
		{
		}
	      if (ErrorFlg)
		ErrorStop (MESG);
	      fprintf (pr, "UNTIL(\"%s\");\n", SafeTok (TOKEN));
	      ErrorFlg = COMP (")");
	      MESG = "\")\" is missing ";
	      if (ErrorFlg)
		{
		}
	      if (ErrorFlg)
		ErrorStop (MESG);
	    }
	  if (ErrorFlg)
	    {
	      ErrorFlg = COMP ("SKIP");
	      MESG = "\"SKIP\" is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		  ErrorFlg = COMP ("(");
		  MESG = "\"(\" is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  int STRINGS (void);
		  ErrorFlg = STRINGS ();
		  MESG = "STRINGS is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  fprintf (pr, "SKIP(\"%s\");\n", SafeTok (TOKEN));
		  ErrorFlg = COMP (")");
		  MESG = "\")\" is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		}
	    }
	  if (ErrorFlg)
	    {
	      ErrorFlg = COMP ("CHECK");
	      MESG = "\"CHECK\" is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		  ErrorFlg = COMP ("(");
		  MESG = "\"(\" is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  int STRINGS (void);
		  ErrorFlg = STRINGS ();
		  MESG = "STRINGS is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  fprintf (pr, "ErrorFlg = CHECK(\"%s\");\n", SafeTok (TOKEN));
		  ErrorFlg = COMP (")");
		  MESG = "\")\" is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		}
	    }
	  if (ErrorFlg)
	    {
	      int ID (void);
	      ErrorFlg = ID ();
	      MESG = "ID is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		  if (strcmp (TOKEN, "NOT") == 0)
		    {
		      ErrorFlg = 1;
		      FilePointResume (tellsave);
		      return ErrorFlg;
		    }
		  fprintf (pr, "int %s(void);\n", SafeIdent (TOKEN));
		  fprintf (pr, "ErrorFlg = %s();\n", SafeIdent (TOKEN));
		  fprintf (pr, "MESG=\"%s is missing \";\n", SafeTok (TOKEN));
		  fprintf (pr, "if (ErrorFlg) {\n");
		  
		  do
		    {
		      long chktell1, chktell2;
		      chktell1 = FilePointSave ();
		      int ErrMESG (void);
		      ErrorFlg = ErrMESG ();
		      MESG = "ErrMESG is missing ";
		      if (ErrorFlg)
			{
			}
		      if (!ErrorFlg)
			{
			}
		      if (ErrorFlg)
			{
			  int ErrAction (void);
			  ErrorFlg = ErrAction ();
			  MESG = "ErrAction is missing ";
			  if (ErrorFlg)
			    {
			    }
			  if (!ErrorFlg)
			    {
			    }
			}
		      chktell2 = FilePointSave ();
		      if ((chktell1 == chktell2) && !ErrorFlg)
			ErrorStop ("endless loop occured");
		    }
		  while (!ErrorFlg);
		  ErrorFlg = 0;
		  MESG = NULL;
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  fprintf (pr, "}\n");
		}
	    }
	  if (ErrorFlg)
	    {
	      int STRINGS (void);
	      ErrorFlg = STRINGS ();
	      MESG = "STRINGS is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		  fprintf (pr, "ErrorFlg = COMP(\"%s\");\n", SafeTok (TOKEN));
		  fprintf (pr, "MESG=\"\\\"%s\\\" is missing \";\n", SafeTok (TOKEN));
		  fprintf (pr, "if (ErrorFlg) {\n");
		  
		  do
		    {
		      long chktell1, chktell2;
		      chktell1 = FilePointSave ();
		      int ErrMESG (void);
		      ErrorFlg = ErrMESG ();
		      MESG = "ErrMESG is missing ";
		      if (ErrorFlg)
			{
			}
		      if (!ErrorFlg)
			{
			}
		      if (ErrorFlg)
			{
			  int ErrAction (void);
			  ErrorFlg = ErrAction ();
			  MESG = "ErrAction is missing ";
			  if (ErrorFlg)
			    {
			    }
			  if (!ErrorFlg)
			    {
			    }
			}
		      chktell2 = FilePointSave ();
		      if ((chktell1 == chktell2) && !ErrorFlg)
			ErrorStop ("endless loop occured");
		    }
		  while (!ErrorFlg);
		  ErrorFlg = 0;
		  MESG = NULL;
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  fprintf (pr, "}\n");
		}
	    }
	  if (ErrorFlg)
	    {
	      int block (void);
	      ErrorFlg = block ();
	      MESG = "block is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	    }
	  if (ErrorFlg)
	    {
	      ErrorFlg = COMP ("[");
	      MESG = "\"[\" is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		  int Term (void);
		  ErrorFlg = Term ();
		  MESG = "Term is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  ErrorFlg = COMP ("]");
		  MESG = "\"]\" is missing ";
		  if (ErrorFlg)
		    {
		    }
		  if (ErrorFlg)
		    ErrorStop (MESG);
		  fprintf (pr, "ErrorFlg = 0;\nMESG=NULL;\n");
		}
	    }
	  if (ErrorFlg)
	    {
	      int loop (void);
	      ErrorFlg = loop ();
	      MESG = "loop is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	    }
	  if (!ErrorFlg)
	    nloop++;
	}
      while (0);
    }
    if (!ErrorFlg)
      {
      }
  }
  return ErrorFlg;
}
int
block () 
{
  ErrorFlg = 0;
  MESG = NULL;
  ErrorFlg = COMP ("(");
  MESG = "\"(\" is missing ";
  if (ErrorFlg)
    {
    }
  if (!ErrorFlg)
    {
      fprintf (pr, "{\nint nloop = 0;\n");
      fprintf (pr, "do {\n");
      fprintf (pr, "long chktell1,chktell2;\n");
      fprintf (pr, "chktell1=FilePointSave();\n");
      int Term (void);
      ErrorFlg = Term ();
      MESG = "Term is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
      fprintf (pr, "if (!ErrorFlg) nloop++;\n");
      ErrorFlg = COMP (")");
      MESG = "\")\" is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
      fprintf (pr, "}while(0);\n}\n");
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  int ErrMESG (void);
	  ErrorFlg = ErrMESG ();
	  MESG = "ErrMESG is missing ";
	  if (ErrorFlg)
	    {
	    }
	  if (!ErrorFlg)
	    {
	    }
	  if (ErrorFlg)
	    {
	      int ErrAction (void);
	      ErrorFlg = ErrAction ();
	      MESG = "ErrAction is missing ";
	      if (ErrorFlg)
		{
		}
	      if (!ErrorFlg)
		{
		}
	    }
	  chktell2 = FilePointSave ();
	  if ((chktell1 == chktell2) && !ErrorFlg)
	    ErrorStop ("endless loop occured");
	}
      while (!ErrorFlg);
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
    }
  return ErrorFlg;
}
int
loop () 
{
  ErrorFlg = 0;
  MESG = NULL;
  ErrorFlg = COMP ("{");
  MESG = "\"{\" is missing ";
  if (ErrorFlg)
    {
    }
  if (!ErrorFlg)
    {
      fprintf (pr, "do {\n");
      fprintf (pr, "long chktell1,chktell2;\n");
      fprintf (pr, "chktell1=FilePointSave();\n");
      
      do
	{
	  long chktell1, chktell2;
	  chktell1 = FilePointSave ();
	  
	  {
	    int nloop = 0;
	    
	    do
	      {
		long chktell1, chktell2;
		chktell1 = FilePointSave ();
		ErrorFlg = COMP ("NOT");
		MESG = "\"NOT\" is missing ";
		if (ErrorFlg)
		  {
		  }
		if (!ErrorFlg)
		  {
		    ErrorFlg = COMP ("(");
		    MESG = "\"(\" is missing ";
		    if (ErrorFlg)
		      {
		      }
		    if (ErrorFlg)
		      ErrorStop (MESG);
		    
		    {
		      int nloop = 0;
		      
		      do
			{
			  long chktell1, chktell2;
			  chktell1 = FilePointSave ();
			  int STRINGS (void);
			  ErrorFlg = STRINGS ();
			  MESG = "STRINGS is missing ";
			  if (ErrorFlg)
			    {
			    }
			  if (!ErrorFlg)
			    {
			      fprintf (pr, "if (NOT(\"%s\")) break;\n",
					 SafeTok (TOKEN));
			    }
			  if (!ErrorFlg)
			    nloop++;
			}
		      while (0);
		    }
		    if (ErrorFlg)
		      ErrorStop (MESG);
		    ErrorFlg = COMP (")");
		    MESG = "\")\" is missing ";
		    if (ErrorFlg)
		      {
		      }
		    if (ErrorFlg)
		      ErrorStop (MESG);
		  }
		if (!ErrorFlg)
		  nloop++;
	      }
	    while (0);
	  }
	  if (!ErrorFlg)
	    {
	    }
	  chktell2 = FilePointSave ();
	  if ((chktell1 == chktell2) && !ErrorFlg)
	    ErrorStop ("endless loop occured");
	}
      while (!ErrorFlg);
      ErrorFlg = 0;
      MESG = NULL;
      if (ErrorFlg)
	ErrorStop (MESG);
      int Term (void);
      ErrorFlg = Term ();
      MESG = "Term is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
      ErrorFlg = COMP ("}");
      MESG = "\"}\" is missing ";
      if (ErrorFlg)
	{
	}
      if (ErrorFlg)
	ErrorStop (MESG);
      fprintf (pr, "chktell2=FilePointSave();\n");
      fprintf (pr, "if ((chktell1 == chktell2) && !ErrorFlg)\n");
      fprintf (pr, "  ErrorStop(\"endless loop occured\");\n");
      fprintf (pr, "}while(!ErrorFlg);\n");
      fprintf (pr, "ErrorFlg = 0;\nMESG=NULL;\n");
    }
  return ErrorFlg;
}


