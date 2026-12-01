
// Generated from Lang.g4 by ANTLR 4.13.2


#include "LangVisitor.h"

#include "LangParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct LangParserStaticData final {
  LangParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  LangParserStaticData(const LangParserStaticData&) = delete;
  LangParserStaticData(LangParserStaticData&&) = delete;
  LangParserStaticData& operator=(const LangParserStaticData&) = delete;
  LangParserStaticData& operator=(LangParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag langParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<LangParserStaticData> langParserStaticData = nullptr;

void langParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (langParserStaticData != nullptr) {
    return;
  }
#else
  assert(langParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<LangParserStaticData>(
    std::vector<std::string>{
      "programa", "declaracaoRegistro", "campo", "declaracaoGlobal", "inicializadorGlobal", 
      "tarefa", "parametros", "parametro", "tipoRetorno", "tipo", "inicio", 
      "bloco", "sentenca", "declaracaoLocal", "atribuicao", "destino", "condicional", 
      "repeticao", "chamada", "nomeChamada", "argumentos", "expressao", 
      "ouExpressao", "eExpressao", "igualdade", "comparacao", "aditiva", 
      "multiplicativa", "unaria", "postfix", "primario", "vetorLiteral", 
      "construcaoRegistro", "campoConstruido"
    },
    std::vector<std::string>{
      "", "'registro'", "'tarefa'", "'inicio'", "'devolva'", "'quando'", 
      "'alternativa'", "'durante'", "'pare'", "'prossiga'", "'chame'", "'fixo'", 
      "'inteiro'", "'real'", "'texto'", "'logico'", "'vetor'", "'nada'", 
      "'verdadeiro'", "'falso'", "'nao'", "'e_entao'", "'ou_senao'", "'e'", 
      "'ou'", "'=>'", "'->'", "'=='", "'!='", "'<='", "'>='", "'+'", "'-'", 
      "'*'", "'/'", "'%'", "'<'", "'>'", "':'", "','", "';'", "'('", "')'", 
      "'['", "']'", "'{'", "'}'", "'.'"
    },
    std::vector<std::string>{
      "", "REGISTRO", "TAREFA", "INICIO", "DEVOLVA", "QUANDO", "ALTERNATIVA", 
      "DURANTE", "PARE", "PROSSIGA", "CHAME", "FIXO", "INTEIRO", "REAL", 
      "TEXTO", "LOGICO", "VETOR", "NADA", "VERDADEIRO", "FALSO", "NAO", 
      "E_ENTAO", "OU_SENAO", "E", "OU", "SETA", "SETA_RETORNO", "IGUAL", 
      "DIFERENTE", "MENOR_IGUAL", "MAIOR_IGUAL", "MAIS", "MENOS", "MULTIPLICACAO", 
      "DIVISAO", "RESTO", "MENOR", "MAIOR", "DOIS_PONTOS", "VIRGULA", "PV", 
      "ABRE_PARENTESE", "FECHA_PARENTESE", "ABRE_COLCHETE", "FECHA_COLCHETE", 
      "ABRE", "FECHA", "ACESSO_CAMPO", "REAL_LITERAL", "INTEIRO_LITERAL", 
      "TEXTO_LITERAL", "ID", "COMENTARIO", "ESPACO"
    }
  );
  static const int32_t serializedATNSegment[] = {
  	4,1,53,372,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,2,31,7,31,2,32,7,32,2,33,7,33,1,0,5,0,70,8,0,10,
  	0,12,0,73,9,0,1,0,5,0,76,8,0,10,0,12,0,79,9,0,1,0,5,0,82,8,0,10,0,12,
  	0,85,9,0,1,0,1,0,1,0,1,1,1,1,1,1,1,1,4,1,94,8,1,11,1,12,1,95,1,1,1,1,
  	1,2,1,2,1,2,1,2,1,2,1,3,3,3,106,8,3,1,3,3,3,109,8,3,1,3,1,3,1,3,1,3,1,
  	3,1,4,1,4,1,4,1,5,1,5,1,5,1,5,3,5,123,8,5,1,5,1,5,1,5,1,5,1,5,1,6,1,6,
  	1,6,5,6,133,8,6,10,6,12,6,136,9,6,1,7,1,7,1,7,1,7,1,8,1,8,3,8,144,8,8,
  	1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,1,9,3,9,158,8,9,1,10,1,10,
  	1,10,1,11,1,11,5,11,165,8,11,10,11,12,11,168,9,11,1,11,1,11,1,12,1,12,
  	1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,
  	1,12,1,12,1,12,1,12,1,12,1,12,1,12,1,12,3,12,196,8,12,1,12,3,12,199,8,
  	12,1,13,1,13,1,13,3,13,204,8,13,1,13,3,13,207,8,13,1,13,1,13,1,13,1,13,
  	1,14,1,14,1,14,1,14,1,15,1,15,1,15,1,15,1,15,1,15,1,15,5,15,224,8,15,
  	10,15,12,15,227,9,15,1,16,1,16,1,16,1,16,1,16,1,16,1,16,1,16,5,16,237,
  	8,16,10,16,12,16,240,9,16,1,16,1,16,3,16,244,8,16,1,17,1,17,1,17,1,17,
  	1,18,1,18,1,18,3,18,253,8,18,1,18,1,18,1,19,1,19,1,20,1,20,1,20,5,20,
  	262,8,20,10,20,12,20,265,9,20,1,21,1,21,1,22,1,22,1,22,5,22,272,8,22,
  	10,22,12,22,275,9,22,1,23,1,23,1,23,5,23,280,8,23,10,23,12,23,283,9,23,
  	1,24,1,24,1,24,3,24,288,8,24,1,25,1,25,1,25,3,25,293,8,25,1,26,1,26,1,
  	26,5,26,298,8,26,10,26,12,26,301,9,26,1,27,1,27,1,27,5,27,306,8,27,10,
  	27,12,27,309,9,27,1,28,1,28,1,28,3,28,314,8,28,1,29,1,29,1,29,1,29,1,
  	29,1,29,1,29,5,29,323,8,29,10,29,12,29,326,9,29,1,30,1,30,1,30,1,30,1,
  	30,1,30,1,30,1,30,1,30,1,30,1,30,1,30,1,30,3,30,341,8,30,1,31,1,31,1,
  	31,1,31,5,31,347,8,31,10,31,12,31,350,9,31,1,31,1,31,1,32,1,32,1,32,1,
  	32,1,32,5,32,359,8,32,10,32,12,32,362,9,32,3,32,364,8,32,1,32,1,32,1,
  	33,1,33,1,33,1,33,1,33,0,0,34,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,
  	30,32,34,36,38,40,42,44,46,48,50,52,54,56,58,60,62,64,66,0,8,2,0,12,15,
  	51,51,2,0,22,22,24,24,2,0,21,21,23,23,1,0,27,28,2,0,29,30,36,37,1,0,31,
  	32,1,0,33,35,2,0,20,20,31,32,390,0,71,1,0,0,0,2,89,1,0,0,0,4,99,1,0,0,
  	0,6,105,1,0,0,0,8,115,1,0,0,0,10,118,1,0,0,0,12,129,1,0,0,0,14,137,1,
  	0,0,0,16,143,1,0,0,0,18,157,1,0,0,0,20,159,1,0,0,0,22,162,1,0,0,0,24,
  	198,1,0,0,0,26,203,1,0,0,0,28,212,1,0,0,0,30,216,1,0,0,0,32,228,1,0,0,
  	0,34,245,1,0,0,0,36,249,1,0,0,0,38,256,1,0,0,0,40,258,1,0,0,0,42,266,
  	1,0,0,0,44,268,1,0,0,0,46,276,1,0,0,0,48,284,1,0,0,0,50,289,1,0,0,0,52,
  	294,1,0,0,0,54,302,1,0,0,0,56,313,1,0,0,0,58,315,1,0,0,0,60,340,1,0,0,
  	0,62,342,1,0,0,0,64,353,1,0,0,0,66,367,1,0,0,0,68,70,3,2,1,0,69,68,1,
  	0,0,0,70,73,1,0,0,0,71,69,1,0,0,0,71,72,1,0,0,0,72,77,1,0,0,0,73,71,1,
  	0,0,0,74,76,3,6,3,0,75,74,1,0,0,0,76,79,1,0,0,0,77,75,1,0,0,0,77,78,1,
  	0,0,0,78,83,1,0,0,0,79,77,1,0,0,0,80,82,3,10,5,0,81,80,1,0,0,0,82,85,
  	1,0,0,0,83,81,1,0,0,0,83,84,1,0,0,0,84,86,1,0,0,0,85,83,1,0,0,0,86,87,
  	3,20,10,0,87,88,5,0,0,1,88,1,1,0,0,0,89,90,5,1,0,0,90,91,5,51,0,0,91,
  	93,5,45,0,0,92,94,3,4,2,0,93,92,1,0,0,0,94,95,1,0,0,0,95,93,1,0,0,0,95,
  	96,1,0,0,0,96,97,1,0,0,0,97,98,5,46,0,0,98,3,1,0,0,0,99,100,5,51,0,0,
  	100,101,5,38,0,0,101,102,3,18,9,0,102,103,5,40,0,0,103,5,1,0,0,0,104,
  	106,3,8,4,0,105,104,1,0,0,0,105,106,1,0,0,0,106,108,1,0,0,0,107,109,5,
  	11,0,0,108,107,1,0,0,0,108,109,1,0,0,0,109,110,1,0,0,0,110,111,5,51,0,
  	0,111,112,5,38,0,0,112,113,3,18,9,0,113,114,5,40,0,0,114,7,1,0,0,0,115,
  	116,3,42,21,0,116,117,5,25,0,0,117,9,1,0,0,0,118,119,5,2,0,0,119,120,
  	5,51,0,0,120,122,5,41,0,0,121,123,3,12,6,0,122,121,1,0,0,0,122,123,1,
  	0,0,0,123,124,1,0,0,0,124,125,5,42,0,0,125,126,5,26,0,0,126,127,3,16,
  	8,0,127,128,3,22,11,0,128,11,1,0,0,0,129,134,3,14,7,0,130,131,5,39,0,
  	0,131,133,3,14,7,0,132,130,1,0,0,0,133,136,1,0,0,0,134,132,1,0,0,0,134,
  	135,1,0,0,0,135,13,1,0,0,0,136,134,1,0,0,0,137,138,5,51,0,0,138,139,5,
  	38,0,0,139,140,3,18,9,0,140,15,1,0,0,0,141,144,3,18,9,0,142,144,5,17,
  	0,0,143,141,1,0,0,0,143,142,1,0,0,0,144,17,1,0,0,0,145,158,5,12,0,0,146,
  	158,5,13,0,0,147,158,5,14,0,0,148,158,5,15,0,0,149,150,5,16,0,0,150,151,
  	5,43,0,0,151,152,3,18,9,0,152,153,5,39,0,0,153,154,5,49,0,0,154,155,5,
  	44,0,0,155,158,1,0,0,0,156,158,5,51,0,0,157,145,1,0,0,0,157,146,1,0,0,
  	0,157,147,1,0,0,0,157,148,1,0,0,0,157,149,1,0,0,0,157,156,1,0,0,0,158,
  	19,1,0,0,0,159,160,5,3,0,0,160,161,3,22,11,0,161,21,1,0,0,0,162,166,5,
  	45,0,0,163,165,3,24,12,0,164,163,1,0,0,0,165,168,1,0,0,0,166,164,1,0,
  	0,0,166,167,1,0,0,0,167,169,1,0,0,0,168,166,1,0,0,0,169,170,5,46,0,0,
  	170,23,1,0,0,0,171,172,3,26,13,0,172,173,5,40,0,0,173,199,1,0,0,0,174,
  	175,3,28,14,0,175,176,5,40,0,0,176,199,1,0,0,0,177,178,3,42,21,0,178,
  	179,5,25,0,0,179,180,5,10,0,0,180,181,3,36,18,0,181,182,5,40,0,0,182,
  	199,1,0,0,0,183,184,5,10,0,0,184,185,3,36,18,0,185,186,5,40,0,0,186,199,
  	1,0,0,0,187,199,3,32,16,0,188,199,3,34,17,0,189,190,5,8,0,0,190,199,5,
  	40,0,0,191,192,5,9,0,0,192,199,5,40,0,0,193,195,5,4,0,0,194,196,3,42,
  	21,0,195,194,1,0,0,0,195,196,1,0,0,0,196,197,1,0,0,0,197,199,5,40,0,0,
  	198,171,1,0,0,0,198,174,1,0,0,0,198,177,1,0,0,0,198,183,1,0,0,0,198,187,
  	1,0,0,0,198,188,1,0,0,0,198,189,1,0,0,0,198,191,1,0,0,0,198,193,1,0,0,
  	0,199,25,1,0,0,0,200,201,3,42,21,0,201,202,5,25,0,0,202,204,1,0,0,0,203,
  	200,1,0,0,0,203,204,1,0,0,0,204,206,1,0,0,0,205,207,5,11,0,0,206,205,
  	1,0,0,0,206,207,1,0,0,0,207,208,1,0,0,0,208,209,5,51,0,0,209,210,5,38,
  	0,0,210,211,3,18,9,0,211,27,1,0,0,0,212,213,3,42,21,0,213,214,5,25,0,
  	0,214,215,3,30,15,0,215,29,1,0,0,0,216,225,5,51,0,0,217,218,5,47,0,0,
  	218,224,5,51,0,0,219,220,5,43,0,0,220,221,3,42,21,0,221,222,5,44,0,0,
  	222,224,1,0,0,0,223,217,1,0,0,0,223,219,1,0,0,0,224,227,1,0,0,0,225,223,
  	1,0,0,0,225,226,1,0,0,0,226,31,1,0,0,0,227,225,1,0,0,0,228,229,5,5,0,
  	0,229,230,3,42,21,0,230,238,3,22,11,0,231,232,5,6,0,0,232,233,5,5,0,0,
  	233,234,3,42,21,0,234,235,3,22,11,0,235,237,1,0,0,0,236,231,1,0,0,0,237,
  	240,1,0,0,0,238,236,1,0,0,0,238,239,1,0,0,0,239,243,1,0,0,0,240,238,1,
  	0,0,0,241,242,5,6,0,0,242,244,3,22,11,0,243,241,1,0,0,0,243,244,1,0,0,
  	0,244,33,1,0,0,0,245,246,5,7,0,0,246,247,3,42,21,0,247,248,3,22,11,0,
  	248,35,1,0,0,0,249,250,3,38,19,0,250,252,5,41,0,0,251,253,3,40,20,0,252,
  	251,1,0,0,0,252,253,1,0,0,0,253,254,1,0,0,0,254,255,5,42,0,0,255,37,1,
  	0,0,0,256,257,7,0,0,0,257,39,1,0,0,0,258,263,3,42,21,0,259,260,5,39,0,
  	0,260,262,3,42,21,0,261,259,1,0,0,0,262,265,1,0,0,0,263,261,1,0,0,0,263,
  	264,1,0,0,0,264,41,1,0,0,0,265,263,1,0,0,0,266,267,3,44,22,0,267,43,1,
  	0,0,0,268,273,3,46,23,0,269,270,7,1,0,0,270,272,3,46,23,0,271,269,1,0,
  	0,0,272,275,1,0,0,0,273,271,1,0,0,0,273,274,1,0,0,0,274,45,1,0,0,0,275,
  	273,1,0,0,0,276,281,3,48,24,0,277,278,7,2,0,0,278,280,3,48,24,0,279,277,
  	1,0,0,0,280,283,1,0,0,0,281,279,1,0,0,0,281,282,1,0,0,0,282,47,1,0,0,
  	0,283,281,1,0,0,0,284,287,3,50,25,0,285,286,7,3,0,0,286,288,3,50,25,0,
  	287,285,1,0,0,0,287,288,1,0,0,0,288,49,1,0,0,0,289,292,3,52,26,0,290,
  	291,7,4,0,0,291,293,3,52,26,0,292,290,1,0,0,0,292,293,1,0,0,0,293,51,
  	1,0,0,0,294,299,3,54,27,0,295,296,7,5,0,0,296,298,3,54,27,0,297,295,1,
  	0,0,0,298,301,1,0,0,0,299,297,1,0,0,0,299,300,1,0,0,0,300,53,1,0,0,0,
  	301,299,1,0,0,0,302,307,3,56,28,0,303,304,7,6,0,0,304,306,3,56,28,0,305,
  	303,1,0,0,0,306,309,1,0,0,0,307,305,1,0,0,0,307,308,1,0,0,0,308,55,1,
  	0,0,0,309,307,1,0,0,0,310,311,7,7,0,0,311,314,3,56,28,0,312,314,3,58,
  	29,0,313,310,1,0,0,0,313,312,1,0,0,0,314,57,1,0,0,0,315,324,3,60,30,0,
  	316,317,5,47,0,0,317,323,5,51,0,0,318,319,5,43,0,0,319,320,3,42,21,0,
  	320,321,5,44,0,0,321,323,1,0,0,0,322,316,1,0,0,0,322,318,1,0,0,0,323,
  	326,1,0,0,0,324,322,1,0,0,0,324,325,1,0,0,0,325,59,1,0,0,0,326,324,1,
  	0,0,0,327,341,5,49,0,0,328,341,5,48,0,0,329,341,5,50,0,0,330,341,5,18,
  	0,0,331,341,5,19,0,0,332,341,3,36,18,0,333,341,5,51,0,0,334,341,3,62,
  	31,0,335,341,3,64,32,0,336,337,5,41,0,0,337,338,3,42,21,0,338,339,5,42,
  	0,0,339,341,1,0,0,0,340,327,1,0,0,0,340,328,1,0,0,0,340,329,1,0,0,0,340,
  	330,1,0,0,0,340,331,1,0,0,0,340,332,1,0,0,0,340,333,1,0,0,0,340,334,1,
  	0,0,0,340,335,1,0,0,0,340,336,1,0,0,0,341,61,1,0,0,0,342,343,5,43,0,0,
  	343,348,3,42,21,0,344,345,5,39,0,0,345,347,3,42,21,0,346,344,1,0,0,0,
  	347,350,1,0,0,0,348,346,1,0,0,0,348,349,1,0,0,0,349,351,1,0,0,0,350,348,
  	1,0,0,0,351,352,5,44,0,0,352,63,1,0,0,0,353,354,5,51,0,0,354,363,5,45,
  	0,0,355,360,3,66,33,0,356,357,5,39,0,0,357,359,3,66,33,0,358,356,1,0,
  	0,0,359,362,1,0,0,0,360,358,1,0,0,0,360,361,1,0,0,0,361,364,1,0,0,0,362,
  	360,1,0,0,0,363,355,1,0,0,0,363,364,1,0,0,0,364,365,1,0,0,0,365,366,5,
  	46,0,0,366,65,1,0,0,0,367,368,5,51,0,0,368,369,5,38,0,0,369,370,3,42,
  	21,0,370,67,1,0,0,0,34,71,77,83,95,105,108,122,134,143,157,166,195,198,
  	203,206,223,225,238,243,252,263,273,281,287,292,299,307,313,322,324,340,
  	348,360,363
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  langParserStaticData = std::move(staticData);
}

}

LangParser::LangParser(TokenStream *input) : LangParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

LangParser::LangParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  LangParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *langParserStaticData->atn, langParserStaticData->decisionToDFA, langParserStaticData->sharedContextCache, options);
}

LangParser::~LangParser() {
  delete _interpreter;
}

const atn::ATN& LangParser::getATN() const {
  return *langParserStaticData->atn;
}

std::string LangParser::getGrammarFileName() const {
  return "Lang.g4";
}

const std::vector<std::string>& LangParser::getRuleNames() const {
  return langParserStaticData->ruleNames;
}

const dfa::Vocabulary& LangParser::getVocabulary() const {
  return langParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView LangParser::getSerializedATN() const {
  return langParserStaticData->serializedATN;
}


//----------------- ProgramaContext ------------------------------------------------------------------

LangParser::ProgramaContext::ProgramaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::InicioContext* LangParser::ProgramaContext::inicio() {
  return getRuleContext<LangParser::InicioContext>(0);
}

tree::TerminalNode* LangParser::ProgramaContext::EOF() {
  return getToken(LangParser::EOF, 0);
}

std::vector<LangParser::DeclaracaoRegistroContext *> LangParser::ProgramaContext::declaracaoRegistro() {
  return getRuleContexts<LangParser::DeclaracaoRegistroContext>();
}

LangParser::DeclaracaoRegistroContext* LangParser::ProgramaContext::declaracaoRegistro(size_t i) {
  return getRuleContext<LangParser::DeclaracaoRegistroContext>(i);
}

std::vector<LangParser::DeclaracaoGlobalContext *> LangParser::ProgramaContext::declaracaoGlobal() {
  return getRuleContexts<LangParser::DeclaracaoGlobalContext>();
}

LangParser::DeclaracaoGlobalContext* LangParser::ProgramaContext::declaracaoGlobal(size_t i) {
  return getRuleContext<LangParser::DeclaracaoGlobalContext>(i);
}

std::vector<LangParser::TarefaContext *> LangParser::ProgramaContext::tarefa() {
  return getRuleContexts<LangParser::TarefaContext>();
}

LangParser::TarefaContext* LangParser::ProgramaContext::tarefa(size_t i) {
  return getRuleContext<LangParser::TarefaContext>(i);
}


size_t LangParser::ProgramaContext::getRuleIndex() const {
  return LangParser::RulePrograma;
}


std::any LangParser::ProgramaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitPrograma(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ProgramaContext* LangParser::programa() {
  ProgramaContext *_localctx = _tracker.createInstance<ProgramaContext>(_ctx, getState());
  enterRule(_localctx, 0, LangParser::RulePrograma);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(71);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::REGISTRO) {
      setState(68);
      declaracaoRegistro();
      setState(73);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(77);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4233126211287040) != 0)) {
      setState(74);
      declaracaoGlobal();
      setState(79);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(83);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::TAREFA) {
      setState(80);
      tarefa();
      setState(85);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(86);
    inicio();
    setState(87);
    match(LangParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DeclaracaoRegistroContext ------------------------------------------------------------------

LangParser::DeclaracaoRegistroContext::DeclaracaoRegistroContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::DeclaracaoRegistroContext::REGISTRO() {
  return getToken(LangParser::REGISTRO, 0);
}

tree::TerminalNode* LangParser::DeclaracaoRegistroContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::DeclaracaoRegistroContext::ABRE() {
  return getToken(LangParser::ABRE, 0);
}

tree::TerminalNode* LangParser::DeclaracaoRegistroContext::FECHA() {
  return getToken(LangParser::FECHA, 0);
}

std::vector<LangParser::CampoContext *> LangParser::DeclaracaoRegistroContext::campo() {
  return getRuleContexts<LangParser::CampoContext>();
}

LangParser::CampoContext* LangParser::DeclaracaoRegistroContext::campo(size_t i) {
  return getRuleContext<LangParser::CampoContext>(i);
}


size_t LangParser::DeclaracaoRegistroContext::getRuleIndex() const {
  return LangParser::RuleDeclaracaoRegistro;
}


std::any LangParser::DeclaracaoRegistroContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitDeclaracaoRegistro(this);
  else
    return visitor->visitChildren(this);
}

LangParser::DeclaracaoRegistroContext* LangParser::declaracaoRegistro() {
  DeclaracaoRegistroContext *_localctx = _tracker.createInstance<DeclaracaoRegistroContext>(_ctx, getState());
  enterRule(_localctx, 2, LangParser::RuleDeclaracaoRegistro);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(89);
    match(LangParser::REGISTRO);
    setState(90);
    match(LangParser::ID);
    setState(91);
    match(LangParser::ABRE);
    setState(93); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(92);
      campo();
      setState(95); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == LangParser::ID);
    setState(97);
    match(LangParser::FECHA);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CampoContext ------------------------------------------------------------------

LangParser::CampoContext::CampoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::CampoContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::CampoContext::DOIS_PONTOS() {
  return getToken(LangParser::DOIS_PONTOS, 0);
}

LangParser::TipoContext* LangParser::CampoContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}

tree::TerminalNode* LangParser::CampoContext::PV() {
  return getToken(LangParser::PV, 0);
}


size_t LangParser::CampoContext::getRuleIndex() const {
  return LangParser::RuleCampo;
}


std::any LangParser::CampoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitCampo(this);
  else
    return visitor->visitChildren(this);
}

LangParser::CampoContext* LangParser::campo() {
  CampoContext *_localctx = _tracker.createInstance<CampoContext>(_ctx, getState());
  enterRule(_localctx, 4, LangParser::RuleCampo);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(99);
    match(LangParser::ID);
    setState(100);
    match(LangParser::DOIS_PONTOS);
    setState(101);
    tipo();
    setState(102);
    match(LangParser::PV);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DeclaracaoGlobalContext ------------------------------------------------------------------

LangParser::DeclaracaoGlobalContext::DeclaracaoGlobalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::DeclaracaoGlobalContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::DeclaracaoGlobalContext::DOIS_PONTOS() {
  return getToken(LangParser::DOIS_PONTOS, 0);
}

LangParser::TipoContext* LangParser::DeclaracaoGlobalContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}

tree::TerminalNode* LangParser::DeclaracaoGlobalContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::InicializadorGlobalContext* LangParser::DeclaracaoGlobalContext::inicializadorGlobal() {
  return getRuleContext<LangParser::InicializadorGlobalContext>(0);
}

tree::TerminalNode* LangParser::DeclaracaoGlobalContext::FIXO() {
  return getToken(LangParser::FIXO, 0);
}


size_t LangParser::DeclaracaoGlobalContext::getRuleIndex() const {
  return LangParser::RuleDeclaracaoGlobal;
}


std::any LangParser::DeclaracaoGlobalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitDeclaracaoGlobal(this);
  else
    return visitor->visitChildren(this);
}

LangParser::DeclaracaoGlobalContext* LangParser::declaracaoGlobal() {
  DeclaracaoGlobalContext *_localctx = _tracker.createInstance<DeclaracaoGlobalContext>(_ctx, getState());
  enterRule(_localctx, 6, LangParser::RuleDeclaracaoGlobal);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(105);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 4, _ctx)) {
    case 1: {
      setState(104);
      inicializadorGlobal();
      break;
    }

    default:
      break;
    }
    setState(108);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::FIXO) {
      setState(107);
      match(LangParser::FIXO);
    }
    setState(110);
    match(LangParser::ID);
    setState(111);
    match(LangParser::DOIS_PONTOS);
    setState(112);
    tipo();
    setState(113);
    match(LangParser::PV);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- InicializadorGlobalContext ------------------------------------------------------------------

LangParser::InicializadorGlobalContext::InicializadorGlobalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::ExpressaoContext* LangParser::InicializadorGlobalContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

tree::TerminalNode* LangParser::InicializadorGlobalContext::SETA() {
  return getToken(LangParser::SETA, 0);
}


size_t LangParser::InicializadorGlobalContext::getRuleIndex() const {
  return LangParser::RuleInicializadorGlobal;
}


std::any LangParser::InicializadorGlobalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitInicializadorGlobal(this);
  else
    return visitor->visitChildren(this);
}

LangParser::InicializadorGlobalContext* LangParser::inicializadorGlobal() {
  InicializadorGlobalContext *_localctx = _tracker.createInstance<InicializadorGlobalContext>(_ctx, getState());
  enterRule(_localctx, 8, LangParser::RuleInicializadorGlobal);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(115);
    expressao();
    setState(116);
    match(LangParser::SETA);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TarefaContext ------------------------------------------------------------------

LangParser::TarefaContext::TarefaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::TarefaContext::TAREFA() {
  return getToken(LangParser::TAREFA, 0);
}

tree::TerminalNode* LangParser::TarefaContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::TarefaContext::ABRE_PARENTESE() {
  return getToken(LangParser::ABRE_PARENTESE, 0);
}

tree::TerminalNode* LangParser::TarefaContext::FECHA_PARENTESE() {
  return getToken(LangParser::FECHA_PARENTESE, 0);
}

tree::TerminalNode* LangParser::TarefaContext::SETA_RETORNO() {
  return getToken(LangParser::SETA_RETORNO, 0);
}

LangParser::TipoRetornoContext* LangParser::TarefaContext::tipoRetorno() {
  return getRuleContext<LangParser::TipoRetornoContext>(0);
}

LangParser::BlocoContext* LangParser::TarefaContext::bloco() {
  return getRuleContext<LangParser::BlocoContext>(0);
}

LangParser::ParametrosContext* LangParser::TarefaContext::parametros() {
  return getRuleContext<LangParser::ParametrosContext>(0);
}


size_t LangParser::TarefaContext::getRuleIndex() const {
  return LangParser::RuleTarefa;
}


std::any LangParser::TarefaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitTarefa(this);
  else
    return visitor->visitChildren(this);
}

LangParser::TarefaContext* LangParser::tarefa() {
  TarefaContext *_localctx = _tracker.createInstance<TarefaContext>(_ctx, getState());
  enterRule(_localctx, 10, LangParser::RuleTarefa);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(118);
    match(LangParser::TAREFA);
    setState(119);
    match(LangParser::ID);
    setState(120);
    match(LangParser::ABRE_PARENTESE);
    setState(122);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::ID) {
      setState(121);
      parametros();
    }
    setState(124);
    match(LangParser::FECHA_PARENTESE);
    setState(125);
    match(LangParser::SETA_RETORNO);
    setState(126);
    tipoRetorno();
    setState(127);
    bloco();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParametrosContext ------------------------------------------------------------------

LangParser::ParametrosContext::ParametrosContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::ParametroContext *> LangParser::ParametrosContext::parametro() {
  return getRuleContexts<LangParser::ParametroContext>();
}

LangParser::ParametroContext* LangParser::ParametrosContext::parametro(size_t i) {
  return getRuleContext<LangParser::ParametroContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::ParametrosContext::VIRGULA() {
  return getTokens(LangParser::VIRGULA);
}

tree::TerminalNode* LangParser::ParametrosContext::VIRGULA(size_t i) {
  return getToken(LangParser::VIRGULA, i);
}


size_t LangParser::ParametrosContext::getRuleIndex() const {
  return LangParser::RuleParametros;
}


std::any LangParser::ParametrosContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitParametros(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ParametrosContext* LangParser::parametros() {
  ParametrosContext *_localctx = _tracker.createInstance<ParametrosContext>(_ctx, getState());
  enterRule(_localctx, 12, LangParser::RuleParametros);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(129);
    parametro();
    setState(134);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::VIRGULA) {
      setState(130);
      match(LangParser::VIRGULA);
      setState(131);
      parametro();
      setState(136);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ParametroContext ------------------------------------------------------------------

LangParser::ParametroContext::ParametroContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::ParametroContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::ParametroContext::DOIS_PONTOS() {
  return getToken(LangParser::DOIS_PONTOS, 0);
}

LangParser::TipoContext* LangParser::ParametroContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}


size_t LangParser::ParametroContext::getRuleIndex() const {
  return LangParser::RuleParametro;
}


std::any LangParser::ParametroContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitParametro(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ParametroContext* LangParser::parametro() {
  ParametroContext *_localctx = _tracker.createInstance<ParametroContext>(_ctx, getState());
  enterRule(_localctx, 14, LangParser::RuleParametro);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(137);
    match(LangParser::ID);
    setState(138);
    match(LangParser::DOIS_PONTOS);
    setState(139);
    tipo();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TipoRetornoContext ------------------------------------------------------------------

LangParser::TipoRetornoContext::TipoRetornoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::TipoContext* LangParser::TipoRetornoContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}

tree::TerminalNode* LangParser::TipoRetornoContext::NADA() {
  return getToken(LangParser::NADA, 0);
}


size_t LangParser::TipoRetornoContext::getRuleIndex() const {
  return LangParser::RuleTipoRetorno;
}


std::any LangParser::TipoRetornoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitTipoRetorno(this);
  else
    return visitor->visitChildren(this);
}

LangParser::TipoRetornoContext* LangParser::tipoRetorno() {
  TipoRetornoContext *_localctx = _tracker.createInstance<TipoRetornoContext>(_ctx, getState());
  enterRule(_localctx, 16, LangParser::RuleTipoRetorno);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(143);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case LangParser::INTEIRO:
      case LangParser::REAL:
      case LangParser::TEXTO:
      case LangParser::LOGICO:
      case LangParser::VETOR:
      case LangParser::ID: {
        enterOuterAlt(_localctx, 1);
        setState(141);
        tipo();
        break;
      }

      case LangParser::NADA: {
        enterOuterAlt(_localctx, 2);
        setState(142);
        match(LangParser::NADA);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TipoContext ------------------------------------------------------------------

LangParser::TipoContext::TipoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::TipoContext::INTEIRO() {
  return getToken(LangParser::INTEIRO, 0);
}

tree::TerminalNode* LangParser::TipoContext::REAL() {
  return getToken(LangParser::REAL, 0);
}

tree::TerminalNode* LangParser::TipoContext::TEXTO() {
  return getToken(LangParser::TEXTO, 0);
}

tree::TerminalNode* LangParser::TipoContext::LOGICO() {
  return getToken(LangParser::LOGICO, 0);
}

tree::TerminalNode* LangParser::TipoContext::VETOR() {
  return getToken(LangParser::VETOR, 0);
}

tree::TerminalNode* LangParser::TipoContext::ABRE_COLCHETE() {
  return getToken(LangParser::ABRE_COLCHETE, 0);
}

LangParser::TipoContext* LangParser::TipoContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}

tree::TerminalNode* LangParser::TipoContext::VIRGULA() {
  return getToken(LangParser::VIRGULA, 0);
}

tree::TerminalNode* LangParser::TipoContext::INTEIRO_LITERAL() {
  return getToken(LangParser::INTEIRO_LITERAL, 0);
}

tree::TerminalNode* LangParser::TipoContext::FECHA_COLCHETE() {
  return getToken(LangParser::FECHA_COLCHETE, 0);
}

tree::TerminalNode* LangParser::TipoContext::ID() {
  return getToken(LangParser::ID, 0);
}


size_t LangParser::TipoContext::getRuleIndex() const {
  return LangParser::RuleTipo;
}


std::any LangParser::TipoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitTipo(this);
  else
    return visitor->visitChildren(this);
}

LangParser::TipoContext* LangParser::tipo() {
  TipoContext *_localctx = _tracker.createInstance<TipoContext>(_ctx, getState());
  enterRule(_localctx, 18, LangParser::RuleTipo);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(157);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case LangParser::INTEIRO: {
        enterOuterAlt(_localctx, 1);
        setState(145);
        match(LangParser::INTEIRO);
        break;
      }

      case LangParser::REAL: {
        enterOuterAlt(_localctx, 2);
        setState(146);
        match(LangParser::REAL);
        break;
      }

      case LangParser::TEXTO: {
        enterOuterAlt(_localctx, 3);
        setState(147);
        match(LangParser::TEXTO);
        break;
      }

      case LangParser::LOGICO: {
        enterOuterAlt(_localctx, 4);
        setState(148);
        match(LangParser::LOGICO);
        break;
      }

      case LangParser::VETOR: {
        enterOuterAlt(_localctx, 5);
        setState(149);
        match(LangParser::VETOR);
        setState(150);
        match(LangParser::ABRE_COLCHETE);
        setState(151);
        tipo();
        setState(152);
        match(LangParser::VIRGULA);
        setState(153);
        match(LangParser::INTEIRO_LITERAL);
        setState(154);
        match(LangParser::FECHA_COLCHETE);
        break;
      }

      case LangParser::ID: {
        enterOuterAlt(_localctx, 6);
        setState(156);
        match(LangParser::ID);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- InicioContext ------------------------------------------------------------------

LangParser::InicioContext::InicioContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::InicioContext::INICIO() {
  return getToken(LangParser::INICIO, 0);
}

LangParser::BlocoContext* LangParser::InicioContext::bloco() {
  return getRuleContext<LangParser::BlocoContext>(0);
}


size_t LangParser::InicioContext::getRuleIndex() const {
  return LangParser::RuleInicio;
}


std::any LangParser::InicioContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitInicio(this);
  else
    return visitor->visitChildren(this);
}

LangParser::InicioContext* LangParser::inicio() {
  InicioContext *_localctx = _tracker.createInstance<InicioContext>(_ctx, getState());
  enterRule(_localctx, 20, LangParser::RuleInicio);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(159);
    match(LangParser::INICIO);
    setState(160);
    bloco();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- BlocoContext ------------------------------------------------------------------

LangParser::BlocoContext::BlocoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::BlocoContext::ABRE() {
  return getToken(LangParser::ABRE, 0);
}

tree::TerminalNode* LangParser::BlocoContext::FECHA() {
  return getToken(LangParser::FECHA, 0);
}

std::vector<LangParser::SentencaContext *> LangParser::BlocoContext::sentenca() {
  return getRuleContexts<LangParser::SentencaContext>();
}

LangParser::SentencaContext* LangParser::BlocoContext::sentenca(size_t i) {
  return getRuleContext<LangParser::SentencaContext>(i);
}


size_t LangParser::BlocoContext::getRuleIndex() const {
  return LangParser::RuleBloco;
}


std::any LangParser::BlocoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitBloco(this);
  else
    return visitor->visitChildren(this);
}

LangParser::BlocoContext* LangParser::bloco() {
  BlocoContext *_localctx = _tracker.createInstance<BlocoContext>(_ctx, getState());
  enterRule(_localctx, 22, LangParser::RuleBloco);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(162);
    match(LangParser::ABRE);
    setState(166);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4233126211289008) != 0)) {
      setState(163);
      sentenca();
      setState(168);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(169);
    match(LangParser::FECHA);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SentencaContext ------------------------------------------------------------------

LangParser::SentencaContext::SentencaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t LangParser::SentencaContext::getRuleIndex() const {
  return LangParser::RuleSentenca;
}

void LangParser::SentencaContext::copyFrom(SentencaContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- SentencaDirecionamentoContext ------------------------------------------------------------------

LangParser::ExpressaoContext* LangParser::SentencaDirecionamentoContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

tree::TerminalNode* LangParser::SentencaDirecionamentoContext::SETA() {
  return getToken(LangParser::SETA, 0);
}

tree::TerminalNode* LangParser::SentencaDirecionamentoContext::CHAME() {
  return getToken(LangParser::CHAME, 0);
}

LangParser::ChamadaContext* LangParser::SentencaDirecionamentoContext::chamada() {
  return getRuleContext<LangParser::ChamadaContext>(0);
}

tree::TerminalNode* LangParser::SentencaDirecionamentoContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaDirecionamentoContext::SentencaDirecionamentoContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaDirecionamentoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaDirecionamento(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaRepeticaoContext ------------------------------------------------------------------

LangParser::RepeticaoContext* LangParser::SentencaRepeticaoContext::repeticao() {
  return getRuleContext<LangParser::RepeticaoContext>(0);
}

LangParser::SentencaRepeticaoContext::SentencaRepeticaoContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaRepeticaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaRepeticao(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaAtribuicaoContext ------------------------------------------------------------------

LangParser::AtribuicaoContext* LangParser::SentencaAtribuicaoContext::atribuicao() {
  return getRuleContext<LangParser::AtribuicaoContext>(0);
}

tree::TerminalNode* LangParser::SentencaAtribuicaoContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaAtribuicaoContext::SentencaAtribuicaoContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaAtribuicaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaAtribuicao(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaCondicionalContext ------------------------------------------------------------------

LangParser::CondicionalContext* LangParser::SentencaCondicionalContext::condicional() {
  return getRuleContext<LangParser::CondicionalContext>(0);
}

LangParser::SentencaCondicionalContext::SentencaCondicionalContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaCondicionalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaCondicional(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaDeclaracaoContext ------------------------------------------------------------------

LangParser::DeclaracaoLocalContext* LangParser::SentencaDeclaracaoContext::declaracaoLocal() {
  return getRuleContext<LangParser::DeclaracaoLocalContext>(0);
}

tree::TerminalNode* LangParser::SentencaDeclaracaoContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaDeclaracaoContext::SentencaDeclaracaoContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaDeclaracaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaDeclaracao(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaPareContext ------------------------------------------------------------------

tree::TerminalNode* LangParser::SentencaPareContext::PARE() {
  return getToken(LangParser::PARE, 0);
}

tree::TerminalNode* LangParser::SentencaPareContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaPareContext::SentencaPareContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaPareContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaPare(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaChamadaContext ------------------------------------------------------------------

tree::TerminalNode* LangParser::SentencaChamadaContext::CHAME() {
  return getToken(LangParser::CHAME, 0);
}

LangParser::ChamadaContext* LangParser::SentencaChamadaContext::chamada() {
  return getRuleContext<LangParser::ChamadaContext>(0);
}

tree::TerminalNode* LangParser::SentencaChamadaContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaChamadaContext::SentencaChamadaContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaChamadaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaChamada(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaDevolvaContext ------------------------------------------------------------------

tree::TerminalNode* LangParser::SentencaDevolvaContext::DEVOLVA() {
  return getToken(LangParser::DEVOLVA, 0);
}

tree::TerminalNode* LangParser::SentencaDevolvaContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::ExpressaoContext* LangParser::SentencaDevolvaContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

LangParser::SentencaDevolvaContext::SentencaDevolvaContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaDevolvaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaDevolva(this);
  else
    return visitor->visitChildren(this);
}
//----------------- SentencaProssigaContext ------------------------------------------------------------------

tree::TerminalNode* LangParser::SentencaProssigaContext::PROSSIGA() {
  return getToken(LangParser::PROSSIGA, 0);
}

tree::TerminalNode* LangParser::SentencaProssigaContext::PV() {
  return getToken(LangParser::PV, 0);
}

LangParser::SentencaProssigaContext::SentencaProssigaContext(SentencaContext *ctx) { copyFrom(ctx); }


std::any LangParser::SentencaProssigaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitSentencaProssiga(this);
  else
    return visitor->visitChildren(this);
}
LangParser::SentencaContext* LangParser::sentenca() {
  SentencaContext *_localctx = _tracker.createInstance<SentencaContext>(_ctx, getState());
  enterRule(_localctx, 24, LangParser::RuleSentenca);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(198);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 12, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<LangParser::SentencaDeclaracaoContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(171);
      declaracaoLocal();
      setState(172);
      match(LangParser::PV);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<LangParser::SentencaAtribuicaoContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(174);
      atribuicao();
      setState(175);
      match(LangParser::PV);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<LangParser::SentencaDirecionamentoContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(177);
      expressao();
      setState(178);
      match(LangParser::SETA);
      setState(179);
      match(LangParser::CHAME);
      setState(180);
      chamada();
      setState(181);
      match(LangParser::PV);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<LangParser::SentencaChamadaContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(183);
      match(LangParser::CHAME);
      setState(184);
      chamada();
      setState(185);
      match(LangParser::PV);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<LangParser::SentencaCondicionalContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(187);
      condicional();
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<LangParser::SentencaRepeticaoContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(188);
      repeticao();
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<LangParser::SentencaPareContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(189);
      match(LangParser::PARE);
      setState(190);
      match(LangParser::PV);
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<LangParser::SentencaProssigaContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(191);
      match(LangParser::PROSSIGA);
      setState(192);
      match(LangParser::PV);
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<LangParser::SentencaDevolvaContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(193);
      match(LangParser::DEVOLVA);
      setState(195);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 4233126211284992) != 0)) {
        setState(194);
        expressao();
      }
      setState(197);
      match(LangParser::PV);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DeclaracaoLocalContext ------------------------------------------------------------------

LangParser::DeclaracaoLocalContext::DeclaracaoLocalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::DeclaracaoLocalContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::DeclaracaoLocalContext::DOIS_PONTOS() {
  return getToken(LangParser::DOIS_PONTOS, 0);
}

LangParser::TipoContext* LangParser::DeclaracaoLocalContext::tipo() {
  return getRuleContext<LangParser::TipoContext>(0);
}

LangParser::ExpressaoContext* LangParser::DeclaracaoLocalContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

tree::TerminalNode* LangParser::DeclaracaoLocalContext::SETA() {
  return getToken(LangParser::SETA, 0);
}

tree::TerminalNode* LangParser::DeclaracaoLocalContext::FIXO() {
  return getToken(LangParser::FIXO, 0);
}


size_t LangParser::DeclaracaoLocalContext::getRuleIndex() const {
  return LangParser::RuleDeclaracaoLocal;
}


std::any LangParser::DeclaracaoLocalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitDeclaracaoLocal(this);
  else
    return visitor->visitChildren(this);
}

LangParser::DeclaracaoLocalContext* LangParser::declaracaoLocal() {
  DeclaracaoLocalContext *_localctx = _tracker.createInstance<DeclaracaoLocalContext>(_ctx, getState());
  enterRule(_localctx, 26, LangParser::RuleDeclaracaoLocal);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(203);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 13, _ctx)) {
    case 1: {
      setState(200);
      expressao();
      setState(201);
      match(LangParser::SETA);
      break;
    }

    default:
      break;
    }
    setState(206);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::FIXO) {
      setState(205);
      match(LangParser::FIXO);
    }
    setState(208);
    match(LangParser::ID);
    setState(209);
    match(LangParser::DOIS_PONTOS);
    setState(210);
    tipo();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AtribuicaoContext ------------------------------------------------------------------

LangParser::AtribuicaoContext::AtribuicaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::ExpressaoContext* LangParser::AtribuicaoContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

tree::TerminalNode* LangParser::AtribuicaoContext::SETA() {
  return getToken(LangParser::SETA, 0);
}

LangParser::DestinoContext* LangParser::AtribuicaoContext::destino() {
  return getRuleContext<LangParser::DestinoContext>(0);
}


size_t LangParser::AtribuicaoContext::getRuleIndex() const {
  return LangParser::RuleAtribuicao;
}


std::any LangParser::AtribuicaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitAtribuicao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::AtribuicaoContext* LangParser::atribuicao() {
  AtribuicaoContext *_localctx = _tracker.createInstance<AtribuicaoContext>(_ctx, getState());
  enterRule(_localctx, 28, LangParser::RuleAtribuicao);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(212);
    expressao();
    setState(213);
    match(LangParser::SETA);
    setState(214);
    destino();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DestinoContext ------------------------------------------------------------------

LangParser::DestinoContext::DestinoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> LangParser::DestinoContext::ID() {
  return getTokens(LangParser::ID);
}

tree::TerminalNode* LangParser::DestinoContext::ID(size_t i) {
  return getToken(LangParser::ID, i);
}

std::vector<tree::TerminalNode *> LangParser::DestinoContext::ACESSO_CAMPO() {
  return getTokens(LangParser::ACESSO_CAMPO);
}

tree::TerminalNode* LangParser::DestinoContext::ACESSO_CAMPO(size_t i) {
  return getToken(LangParser::ACESSO_CAMPO, i);
}

std::vector<tree::TerminalNode *> LangParser::DestinoContext::ABRE_COLCHETE() {
  return getTokens(LangParser::ABRE_COLCHETE);
}

tree::TerminalNode* LangParser::DestinoContext::ABRE_COLCHETE(size_t i) {
  return getToken(LangParser::ABRE_COLCHETE, i);
}

std::vector<LangParser::ExpressaoContext *> LangParser::DestinoContext::expressao() {
  return getRuleContexts<LangParser::ExpressaoContext>();
}

LangParser::ExpressaoContext* LangParser::DestinoContext::expressao(size_t i) {
  return getRuleContext<LangParser::ExpressaoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::DestinoContext::FECHA_COLCHETE() {
  return getTokens(LangParser::FECHA_COLCHETE);
}

tree::TerminalNode* LangParser::DestinoContext::FECHA_COLCHETE(size_t i) {
  return getToken(LangParser::FECHA_COLCHETE, i);
}


size_t LangParser::DestinoContext::getRuleIndex() const {
  return LangParser::RuleDestino;
}


std::any LangParser::DestinoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitDestino(this);
  else
    return visitor->visitChildren(this);
}

LangParser::DestinoContext* LangParser::destino() {
  DestinoContext *_localctx = _tracker.createInstance<DestinoContext>(_ctx, getState());
  enterRule(_localctx, 30, LangParser::RuleDestino);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(216);
    match(LangParser::ID);
    setState(225);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::ABRE_COLCHETE

    || _la == LangParser::ACESSO_CAMPO) {
      setState(223);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case LangParser::ACESSO_CAMPO: {
          setState(217);
          match(LangParser::ACESSO_CAMPO);
          setState(218);
          match(LangParser::ID);
          break;
        }

        case LangParser::ABRE_COLCHETE: {
          setState(219);
          match(LangParser::ABRE_COLCHETE);
          setState(220);
          expressao();
          setState(221);
          match(LangParser::FECHA_COLCHETE);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(227);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CondicionalContext ------------------------------------------------------------------

LangParser::CondicionalContext::CondicionalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> LangParser::CondicionalContext::QUANDO() {
  return getTokens(LangParser::QUANDO);
}

tree::TerminalNode* LangParser::CondicionalContext::QUANDO(size_t i) {
  return getToken(LangParser::QUANDO, i);
}

std::vector<LangParser::ExpressaoContext *> LangParser::CondicionalContext::expressao() {
  return getRuleContexts<LangParser::ExpressaoContext>();
}

LangParser::ExpressaoContext* LangParser::CondicionalContext::expressao(size_t i) {
  return getRuleContext<LangParser::ExpressaoContext>(i);
}

std::vector<LangParser::BlocoContext *> LangParser::CondicionalContext::bloco() {
  return getRuleContexts<LangParser::BlocoContext>();
}

LangParser::BlocoContext* LangParser::CondicionalContext::bloco(size_t i) {
  return getRuleContext<LangParser::BlocoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::CondicionalContext::ALTERNATIVA() {
  return getTokens(LangParser::ALTERNATIVA);
}

tree::TerminalNode* LangParser::CondicionalContext::ALTERNATIVA(size_t i) {
  return getToken(LangParser::ALTERNATIVA, i);
}


size_t LangParser::CondicionalContext::getRuleIndex() const {
  return LangParser::RuleCondicional;
}


std::any LangParser::CondicionalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitCondicional(this);
  else
    return visitor->visitChildren(this);
}

LangParser::CondicionalContext* LangParser::condicional() {
  CondicionalContext *_localctx = _tracker.createInstance<CondicionalContext>(_ctx, getState());
  enterRule(_localctx, 32, LangParser::RuleCondicional);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(228);
    match(LangParser::QUANDO);
    setState(229);
    expressao();
    setState(230);
    bloco();
    setState(238);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 17, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(231);
        match(LangParser::ALTERNATIVA);
        setState(232);
        match(LangParser::QUANDO);
        setState(233);
        expressao();
        setState(234);
        bloco(); 
      }
      setState(240);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 17, _ctx);
    }
    setState(243);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::ALTERNATIVA) {
      setState(241);
      match(LangParser::ALTERNATIVA);
      setState(242);
      bloco();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- RepeticaoContext ------------------------------------------------------------------

LangParser::RepeticaoContext::RepeticaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::RepeticaoContext::DURANTE() {
  return getToken(LangParser::DURANTE, 0);
}

LangParser::ExpressaoContext* LangParser::RepeticaoContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

LangParser::BlocoContext* LangParser::RepeticaoContext::bloco() {
  return getRuleContext<LangParser::BlocoContext>(0);
}


size_t LangParser::RepeticaoContext::getRuleIndex() const {
  return LangParser::RuleRepeticao;
}


std::any LangParser::RepeticaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitRepeticao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::RepeticaoContext* LangParser::repeticao() {
  RepeticaoContext *_localctx = _tracker.createInstance<RepeticaoContext>(_ctx, getState());
  enterRule(_localctx, 34, LangParser::RuleRepeticao);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(245);
    match(LangParser::DURANTE);
    setState(246);
    expressao();
    setState(247);
    bloco();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ChamadaContext ------------------------------------------------------------------

LangParser::ChamadaContext::ChamadaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::NomeChamadaContext* LangParser::ChamadaContext::nomeChamada() {
  return getRuleContext<LangParser::NomeChamadaContext>(0);
}

tree::TerminalNode* LangParser::ChamadaContext::ABRE_PARENTESE() {
  return getToken(LangParser::ABRE_PARENTESE, 0);
}

tree::TerminalNode* LangParser::ChamadaContext::FECHA_PARENTESE() {
  return getToken(LangParser::FECHA_PARENTESE, 0);
}

LangParser::ArgumentosContext* LangParser::ChamadaContext::argumentos() {
  return getRuleContext<LangParser::ArgumentosContext>(0);
}


size_t LangParser::ChamadaContext::getRuleIndex() const {
  return LangParser::RuleChamada;
}


std::any LangParser::ChamadaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitChamada(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ChamadaContext* LangParser::chamada() {
  ChamadaContext *_localctx = _tracker.createInstance<ChamadaContext>(_ctx, getState());
  enterRule(_localctx, 36, LangParser::RuleChamada);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(249);
    nomeChamada();
    setState(250);
    match(LangParser::ABRE_PARENTESE);
    setState(252);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 4233126211284992) != 0)) {
      setState(251);
      argumentos();
    }
    setState(254);
    match(LangParser::FECHA_PARENTESE);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NomeChamadaContext ------------------------------------------------------------------

LangParser::NomeChamadaContext::NomeChamadaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::NomeChamadaContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::NomeChamadaContext::INTEIRO() {
  return getToken(LangParser::INTEIRO, 0);
}

tree::TerminalNode* LangParser::NomeChamadaContext::REAL() {
  return getToken(LangParser::REAL, 0);
}

tree::TerminalNode* LangParser::NomeChamadaContext::TEXTO() {
  return getToken(LangParser::TEXTO, 0);
}

tree::TerminalNode* LangParser::NomeChamadaContext::LOGICO() {
  return getToken(LangParser::LOGICO, 0);
}


size_t LangParser::NomeChamadaContext::getRuleIndex() const {
  return LangParser::RuleNomeChamada;
}


std::any LangParser::NomeChamadaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitNomeChamada(this);
  else
    return visitor->visitChildren(this);
}

LangParser::NomeChamadaContext* LangParser::nomeChamada() {
  NomeChamadaContext *_localctx = _tracker.createInstance<NomeChamadaContext>(_ctx, getState());
  enterRule(_localctx, 38, LangParser::RuleNomeChamada);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(256);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 2251799813746688) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ArgumentosContext ------------------------------------------------------------------

LangParser::ArgumentosContext::ArgumentosContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::ExpressaoContext *> LangParser::ArgumentosContext::expressao() {
  return getRuleContexts<LangParser::ExpressaoContext>();
}

LangParser::ExpressaoContext* LangParser::ArgumentosContext::expressao(size_t i) {
  return getRuleContext<LangParser::ExpressaoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::ArgumentosContext::VIRGULA() {
  return getTokens(LangParser::VIRGULA);
}

tree::TerminalNode* LangParser::ArgumentosContext::VIRGULA(size_t i) {
  return getToken(LangParser::VIRGULA, i);
}


size_t LangParser::ArgumentosContext::getRuleIndex() const {
  return LangParser::RuleArgumentos;
}


std::any LangParser::ArgumentosContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitArgumentos(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ArgumentosContext* LangParser::argumentos() {
  ArgumentosContext *_localctx = _tracker.createInstance<ArgumentosContext>(_ctx, getState());
  enterRule(_localctx, 40, LangParser::RuleArgumentos);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(258);
    expressao();
    setState(263);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::VIRGULA) {
      setState(259);
      match(LangParser::VIRGULA);
      setState(260);
      expressao();
      setState(265);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressaoContext ------------------------------------------------------------------

LangParser::ExpressaoContext::ExpressaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::OuExpressaoContext* LangParser::ExpressaoContext::ouExpressao() {
  return getRuleContext<LangParser::OuExpressaoContext>(0);
}


size_t LangParser::ExpressaoContext::getRuleIndex() const {
  return LangParser::RuleExpressao;
}


std::any LangParser::ExpressaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitExpressao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ExpressaoContext* LangParser::expressao() {
  ExpressaoContext *_localctx = _tracker.createInstance<ExpressaoContext>(_ctx, getState());
  enterRule(_localctx, 42, LangParser::RuleExpressao);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(266);
    ouExpressao();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- OuExpressaoContext ------------------------------------------------------------------

LangParser::OuExpressaoContext::OuExpressaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::EExpressaoContext *> LangParser::OuExpressaoContext::eExpressao() {
  return getRuleContexts<LangParser::EExpressaoContext>();
}

LangParser::EExpressaoContext* LangParser::OuExpressaoContext::eExpressao(size_t i) {
  return getRuleContext<LangParser::EExpressaoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::OuExpressaoContext::OU() {
  return getTokens(LangParser::OU);
}

tree::TerminalNode* LangParser::OuExpressaoContext::OU(size_t i) {
  return getToken(LangParser::OU, i);
}

std::vector<tree::TerminalNode *> LangParser::OuExpressaoContext::OU_SENAO() {
  return getTokens(LangParser::OU_SENAO);
}

tree::TerminalNode* LangParser::OuExpressaoContext::OU_SENAO(size_t i) {
  return getToken(LangParser::OU_SENAO, i);
}


size_t LangParser::OuExpressaoContext::getRuleIndex() const {
  return LangParser::RuleOuExpressao;
}


std::any LangParser::OuExpressaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitOuExpressao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::OuExpressaoContext* LangParser::ouExpressao() {
  OuExpressaoContext *_localctx = _tracker.createInstance<OuExpressaoContext>(_ctx, getState());
  enterRule(_localctx, 44, LangParser::RuleOuExpressao);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(268);
    eExpressao();
    setState(273);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::OU_SENAO

    || _la == LangParser::OU) {
      setState(269);
      _la = _input->LA(1);
      if (!(_la == LangParser::OU_SENAO

      || _la == LangParser::OU)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(270);
      eExpressao();
      setState(275);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EExpressaoContext ------------------------------------------------------------------

LangParser::EExpressaoContext::EExpressaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::IgualdadeContext *> LangParser::EExpressaoContext::igualdade() {
  return getRuleContexts<LangParser::IgualdadeContext>();
}

LangParser::IgualdadeContext* LangParser::EExpressaoContext::igualdade(size_t i) {
  return getRuleContext<LangParser::IgualdadeContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::EExpressaoContext::E() {
  return getTokens(LangParser::E);
}

tree::TerminalNode* LangParser::EExpressaoContext::E(size_t i) {
  return getToken(LangParser::E, i);
}

std::vector<tree::TerminalNode *> LangParser::EExpressaoContext::E_ENTAO() {
  return getTokens(LangParser::E_ENTAO);
}

tree::TerminalNode* LangParser::EExpressaoContext::E_ENTAO(size_t i) {
  return getToken(LangParser::E_ENTAO, i);
}


size_t LangParser::EExpressaoContext::getRuleIndex() const {
  return LangParser::RuleEExpressao;
}


std::any LangParser::EExpressaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitEExpressao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::EExpressaoContext* LangParser::eExpressao() {
  EExpressaoContext *_localctx = _tracker.createInstance<EExpressaoContext>(_ctx, getState());
  enterRule(_localctx, 46, LangParser::RuleEExpressao);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(276);
    igualdade();
    setState(281);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::E_ENTAO

    || _la == LangParser::E) {
      setState(277);
      _la = _input->LA(1);
      if (!(_la == LangParser::E_ENTAO

      || _la == LangParser::E)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(278);
      igualdade();
      setState(283);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IgualdadeContext ------------------------------------------------------------------

LangParser::IgualdadeContext::IgualdadeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::ComparacaoContext *> LangParser::IgualdadeContext::comparacao() {
  return getRuleContexts<LangParser::ComparacaoContext>();
}

LangParser::ComparacaoContext* LangParser::IgualdadeContext::comparacao(size_t i) {
  return getRuleContext<LangParser::ComparacaoContext>(i);
}

tree::TerminalNode* LangParser::IgualdadeContext::IGUAL() {
  return getToken(LangParser::IGUAL, 0);
}

tree::TerminalNode* LangParser::IgualdadeContext::DIFERENTE() {
  return getToken(LangParser::DIFERENTE, 0);
}


size_t LangParser::IgualdadeContext::getRuleIndex() const {
  return LangParser::RuleIgualdade;
}


std::any LangParser::IgualdadeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitIgualdade(this);
  else
    return visitor->visitChildren(this);
}

LangParser::IgualdadeContext* LangParser::igualdade() {
  IgualdadeContext *_localctx = _tracker.createInstance<IgualdadeContext>(_ctx, getState());
  enterRule(_localctx, 48, LangParser::RuleIgualdade);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(284);
    comparacao();
    setState(287);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::IGUAL

    || _la == LangParser::DIFERENTE) {
      setState(285);
      _la = _input->LA(1);
      if (!(_la == LangParser::IGUAL

      || _la == LangParser::DIFERENTE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(286);
      comparacao();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ComparacaoContext ------------------------------------------------------------------

LangParser::ComparacaoContext::ComparacaoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::AditivaContext *> LangParser::ComparacaoContext::aditiva() {
  return getRuleContexts<LangParser::AditivaContext>();
}

LangParser::AditivaContext* LangParser::ComparacaoContext::aditiva(size_t i) {
  return getRuleContext<LangParser::AditivaContext>(i);
}

tree::TerminalNode* LangParser::ComparacaoContext::MENOR() {
  return getToken(LangParser::MENOR, 0);
}

tree::TerminalNode* LangParser::ComparacaoContext::MENOR_IGUAL() {
  return getToken(LangParser::MENOR_IGUAL, 0);
}

tree::TerminalNode* LangParser::ComparacaoContext::MAIOR() {
  return getToken(LangParser::MAIOR, 0);
}

tree::TerminalNode* LangParser::ComparacaoContext::MAIOR_IGUAL() {
  return getToken(LangParser::MAIOR_IGUAL, 0);
}


size_t LangParser::ComparacaoContext::getRuleIndex() const {
  return LangParser::RuleComparacao;
}


std::any LangParser::ComparacaoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitComparacao(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ComparacaoContext* LangParser::comparacao() {
  ComparacaoContext *_localctx = _tracker.createInstance<ComparacaoContext>(_ctx, getState());
  enterRule(_localctx, 50, LangParser::RuleComparacao);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(289);
    aditiva();
    setState(292);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 207769042944) != 0)) {
      setState(290);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 207769042944) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(291);
      aditiva();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AditivaContext ------------------------------------------------------------------

LangParser::AditivaContext::AditivaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::MultiplicativaContext *> LangParser::AditivaContext::multiplicativa() {
  return getRuleContexts<LangParser::MultiplicativaContext>();
}

LangParser::MultiplicativaContext* LangParser::AditivaContext::multiplicativa(size_t i) {
  return getRuleContext<LangParser::MultiplicativaContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::AditivaContext::MAIS() {
  return getTokens(LangParser::MAIS);
}

tree::TerminalNode* LangParser::AditivaContext::MAIS(size_t i) {
  return getToken(LangParser::MAIS, i);
}

std::vector<tree::TerminalNode *> LangParser::AditivaContext::MENOS() {
  return getTokens(LangParser::MENOS);
}

tree::TerminalNode* LangParser::AditivaContext::MENOS(size_t i) {
  return getToken(LangParser::MENOS, i);
}


size_t LangParser::AditivaContext::getRuleIndex() const {
  return LangParser::RuleAditiva;
}


std::any LangParser::AditivaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitAditiva(this);
  else
    return visitor->visitChildren(this);
}

LangParser::AditivaContext* LangParser::aditiva() {
  AditivaContext *_localctx = _tracker.createInstance<AditivaContext>(_ctx, getState());
  enterRule(_localctx, 52, LangParser::RuleAditiva);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(294);
    multiplicativa();
    setState(299);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::MAIS

    || _la == LangParser::MENOS) {
      setState(295);
      _la = _input->LA(1);
      if (!(_la == LangParser::MAIS

      || _la == LangParser::MENOS)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(296);
      multiplicativa();
      setState(301);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MultiplicativaContext ------------------------------------------------------------------

LangParser::MultiplicativaContext::MultiplicativaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<LangParser::UnariaContext *> LangParser::MultiplicativaContext::unaria() {
  return getRuleContexts<LangParser::UnariaContext>();
}

LangParser::UnariaContext* LangParser::MultiplicativaContext::unaria(size_t i) {
  return getRuleContext<LangParser::UnariaContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::MultiplicativaContext::MULTIPLICACAO() {
  return getTokens(LangParser::MULTIPLICACAO);
}

tree::TerminalNode* LangParser::MultiplicativaContext::MULTIPLICACAO(size_t i) {
  return getToken(LangParser::MULTIPLICACAO, i);
}

std::vector<tree::TerminalNode *> LangParser::MultiplicativaContext::DIVISAO() {
  return getTokens(LangParser::DIVISAO);
}

tree::TerminalNode* LangParser::MultiplicativaContext::DIVISAO(size_t i) {
  return getToken(LangParser::DIVISAO, i);
}

std::vector<tree::TerminalNode *> LangParser::MultiplicativaContext::RESTO() {
  return getTokens(LangParser::RESTO);
}

tree::TerminalNode* LangParser::MultiplicativaContext::RESTO(size_t i) {
  return getToken(LangParser::RESTO, i);
}


size_t LangParser::MultiplicativaContext::getRuleIndex() const {
  return LangParser::RuleMultiplicativa;
}


std::any LangParser::MultiplicativaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitMultiplicativa(this);
  else
    return visitor->visitChildren(this);
}

LangParser::MultiplicativaContext* LangParser::multiplicativa() {
  MultiplicativaContext *_localctx = _tracker.createInstance<MultiplicativaContext>(_ctx, getState());
  enterRule(_localctx, 54, LangParser::RuleMultiplicativa);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(302);
    unaria();
    setState(307);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 60129542144) != 0)) {
      setState(303);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & 60129542144) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(304);
      unaria();
      setState(309);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- UnariaContext ------------------------------------------------------------------

LangParser::UnariaContext::UnariaContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::UnariaContext* LangParser::UnariaContext::unaria() {
  return getRuleContext<LangParser::UnariaContext>(0);
}

tree::TerminalNode* LangParser::UnariaContext::MAIS() {
  return getToken(LangParser::MAIS, 0);
}

tree::TerminalNode* LangParser::UnariaContext::MENOS() {
  return getToken(LangParser::MENOS, 0);
}

tree::TerminalNode* LangParser::UnariaContext::NAO() {
  return getToken(LangParser::NAO, 0);
}

LangParser::PostfixContext* LangParser::UnariaContext::postfix() {
  return getRuleContext<LangParser::PostfixContext>(0);
}


size_t LangParser::UnariaContext::getRuleIndex() const {
  return LangParser::RuleUnaria;
}


std::any LangParser::UnariaContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitUnaria(this);
  else
    return visitor->visitChildren(this);
}

LangParser::UnariaContext* LangParser::unaria() {
  UnariaContext *_localctx = _tracker.createInstance<UnariaContext>(_ctx, getState());
  enterRule(_localctx, 56, LangParser::RuleUnaria);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(313);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case LangParser::NAO:
      case LangParser::MAIS:
      case LangParser::MENOS: {
        enterOuterAlt(_localctx, 1);
        setState(310);
        _la = _input->LA(1);
        if (!((((_la & ~ 0x3fULL) == 0) &&
          ((1ULL << _la) & 6443499520) != 0))) {
        _errHandler->recoverInline(this);
        }
        else {
          _errHandler->reportMatch(this);
          consume();
        }
        setState(311);
        unaria();
        break;
      }

      case LangParser::INTEIRO:
      case LangParser::REAL:
      case LangParser::TEXTO:
      case LangParser::LOGICO:
      case LangParser::VERDADEIRO:
      case LangParser::FALSO:
      case LangParser::ABRE_PARENTESE:
      case LangParser::ABRE_COLCHETE:
      case LangParser::REAL_LITERAL:
      case LangParser::INTEIRO_LITERAL:
      case LangParser::TEXTO_LITERAL:
      case LangParser::ID: {
        enterOuterAlt(_localctx, 2);
        setState(312);
        postfix();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PostfixContext ------------------------------------------------------------------

LangParser::PostfixContext::PostfixContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

LangParser::PrimarioContext* LangParser::PostfixContext::primario() {
  return getRuleContext<LangParser::PrimarioContext>(0);
}

std::vector<tree::TerminalNode *> LangParser::PostfixContext::ACESSO_CAMPO() {
  return getTokens(LangParser::ACESSO_CAMPO);
}

tree::TerminalNode* LangParser::PostfixContext::ACESSO_CAMPO(size_t i) {
  return getToken(LangParser::ACESSO_CAMPO, i);
}

std::vector<tree::TerminalNode *> LangParser::PostfixContext::ID() {
  return getTokens(LangParser::ID);
}

tree::TerminalNode* LangParser::PostfixContext::ID(size_t i) {
  return getToken(LangParser::ID, i);
}

std::vector<tree::TerminalNode *> LangParser::PostfixContext::ABRE_COLCHETE() {
  return getTokens(LangParser::ABRE_COLCHETE);
}

tree::TerminalNode* LangParser::PostfixContext::ABRE_COLCHETE(size_t i) {
  return getToken(LangParser::ABRE_COLCHETE, i);
}

std::vector<LangParser::ExpressaoContext *> LangParser::PostfixContext::expressao() {
  return getRuleContexts<LangParser::ExpressaoContext>();
}

LangParser::ExpressaoContext* LangParser::PostfixContext::expressao(size_t i) {
  return getRuleContext<LangParser::ExpressaoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::PostfixContext::FECHA_COLCHETE() {
  return getTokens(LangParser::FECHA_COLCHETE);
}

tree::TerminalNode* LangParser::PostfixContext::FECHA_COLCHETE(size_t i) {
  return getToken(LangParser::FECHA_COLCHETE, i);
}


size_t LangParser::PostfixContext::getRuleIndex() const {
  return LangParser::RulePostfix;
}


std::any LangParser::PostfixContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitPostfix(this);
  else
    return visitor->visitChildren(this);
}

LangParser::PostfixContext* LangParser::postfix() {
  PostfixContext *_localctx = _tracker.createInstance<PostfixContext>(_ctx, getState());
  enterRule(_localctx, 58, LangParser::RulePostfix);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(315);
    primario();
    setState(324);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::ABRE_COLCHETE

    || _la == LangParser::ACESSO_CAMPO) {
      setState(322);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case LangParser::ACESSO_CAMPO: {
          setState(316);
          match(LangParser::ACESSO_CAMPO);
          setState(317);
          match(LangParser::ID);
          break;
        }

        case LangParser::ABRE_COLCHETE: {
          setState(318);
          match(LangParser::ABRE_COLCHETE);
          setState(319);
          expressao();
          setState(320);
          match(LangParser::FECHA_COLCHETE);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      setState(326);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PrimarioContext ------------------------------------------------------------------

LangParser::PrimarioContext::PrimarioContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::PrimarioContext::INTEIRO_LITERAL() {
  return getToken(LangParser::INTEIRO_LITERAL, 0);
}

tree::TerminalNode* LangParser::PrimarioContext::REAL_LITERAL() {
  return getToken(LangParser::REAL_LITERAL, 0);
}

tree::TerminalNode* LangParser::PrimarioContext::TEXTO_LITERAL() {
  return getToken(LangParser::TEXTO_LITERAL, 0);
}

tree::TerminalNode* LangParser::PrimarioContext::VERDADEIRO() {
  return getToken(LangParser::VERDADEIRO, 0);
}

tree::TerminalNode* LangParser::PrimarioContext::FALSO() {
  return getToken(LangParser::FALSO, 0);
}

LangParser::ChamadaContext* LangParser::PrimarioContext::chamada() {
  return getRuleContext<LangParser::ChamadaContext>(0);
}

tree::TerminalNode* LangParser::PrimarioContext::ID() {
  return getToken(LangParser::ID, 0);
}

LangParser::VetorLiteralContext* LangParser::PrimarioContext::vetorLiteral() {
  return getRuleContext<LangParser::VetorLiteralContext>(0);
}

LangParser::ConstrucaoRegistroContext* LangParser::PrimarioContext::construcaoRegistro() {
  return getRuleContext<LangParser::ConstrucaoRegistroContext>(0);
}

tree::TerminalNode* LangParser::PrimarioContext::ABRE_PARENTESE() {
  return getToken(LangParser::ABRE_PARENTESE, 0);
}

LangParser::ExpressaoContext* LangParser::PrimarioContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}

tree::TerminalNode* LangParser::PrimarioContext::FECHA_PARENTESE() {
  return getToken(LangParser::FECHA_PARENTESE, 0);
}


size_t LangParser::PrimarioContext::getRuleIndex() const {
  return LangParser::RulePrimario;
}


std::any LangParser::PrimarioContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitPrimario(this);
  else
    return visitor->visitChildren(this);
}

LangParser::PrimarioContext* LangParser::primario() {
  PrimarioContext *_localctx = _tracker.createInstance<PrimarioContext>(_ctx, getState());
  enterRule(_localctx, 60, LangParser::RulePrimario);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(340);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 30, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(327);
      match(LangParser::INTEIRO_LITERAL);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(328);
      match(LangParser::REAL_LITERAL);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(329);
      match(LangParser::TEXTO_LITERAL);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(330);
      match(LangParser::VERDADEIRO);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(331);
      match(LangParser::FALSO);
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(332);
      chamada();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(333);
      match(LangParser::ID);
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(334);
      vetorLiteral();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(335);
      construcaoRegistro();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(336);
      match(LangParser::ABRE_PARENTESE);
      setState(337);
      expressao();
      setState(338);
      match(LangParser::FECHA_PARENTESE);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VetorLiteralContext ------------------------------------------------------------------

LangParser::VetorLiteralContext::VetorLiteralContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::VetorLiteralContext::ABRE_COLCHETE() {
  return getToken(LangParser::ABRE_COLCHETE, 0);
}

std::vector<LangParser::ExpressaoContext *> LangParser::VetorLiteralContext::expressao() {
  return getRuleContexts<LangParser::ExpressaoContext>();
}

LangParser::ExpressaoContext* LangParser::VetorLiteralContext::expressao(size_t i) {
  return getRuleContext<LangParser::ExpressaoContext>(i);
}

tree::TerminalNode* LangParser::VetorLiteralContext::FECHA_COLCHETE() {
  return getToken(LangParser::FECHA_COLCHETE, 0);
}

std::vector<tree::TerminalNode *> LangParser::VetorLiteralContext::VIRGULA() {
  return getTokens(LangParser::VIRGULA);
}

tree::TerminalNode* LangParser::VetorLiteralContext::VIRGULA(size_t i) {
  return getToken(LangParser::VIRGULA, i);
}


size_t LangParser::VetorLiteralContext::getRuleIndex() const {
  return LangParser::RuleVetorLiteral;
}


std::any LangParser::VetorLiteralContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitVetorLiteral(this);
  else
    return visitor->visitChildren(this);
}

LangParser::VetorLiteralContext* LangParser::vetorLiteral() {
  VetorLiteralContext *_localctx = _tracker.createInstance<VetorLiteralContext>(_ctx, getState());
  enterRule(_localctx, 62, LangParser::RuleVetorLiteral);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(342);
    match(LangParser::ABRE_COLCHETE);
    setState(343);
    expressao();
    setState(348);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == LangParser::VIRGULA) {
      setState(344);
      match(LangParser::VIRGULA);
      setState(345);
      expressao();
      setState(350);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(351);
    match(LangParser::FECHA_COLCHETE);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ConstrucaoRegistroContext ------------------------------------------------------------------

LangParser::ConstrucaoRegistroContext::ConstrucaoRegistroContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::ConstrucaoRegistroContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::ConstrucaoRegistroContext::ABRE() {
  return getToken(LangParser::ABRE, 0);
}

tree::TerminalNode* LangParser::ConstrucaoRegistroContext::FECHA() {
  return getToken(LangParser::FECHA, 0);
}

std::vector<LangParser::CampoConstruidoContext *> LangParser::ConstrucaoRegistroContext::campoConstruido() {
  return getRuleContexts<LangParser::CampoConstruidoContext>();
}

LangParser::CampoConstruidoContext* LangParser::ConstrucaoRegistroContext::campoConstruido(size_t i) {
  return getRuleContext<LangParser::CampoConstruidoContext>(i);
}

std::vector<tree::TerminalNode *> LangParser::ConstrucaoRegistroContext::VIRGULA() {
  return getTokens(LangParser::VIRGULA);
}

tree::TerminalNode* LangParser::ConstrucaoRegistroContext::VIRGULA(size_t i) {
  return getToken(LangParser::VIRGULA, i);
}


size_t LangParser::ConstrucaoRegistroContext::getRuleIndex() const {
  return LangParser::RuleConstrucaoRegistro;
}


std::any LangParser::ConstrucaoRegistroContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitConstrucaoRegistro(this);
  else
    return visitor->visitChildren(this);
}

LangParser::ConstrucaoRegistroContext* LangParser::construcaoRegistro() {
  ConstrucaoRegistroContext *_localctx = _tracker.createInstance<ConstrucaoRegistroContext>(_ctx, getState());
  enterRule(_localctx, 64, LangParser::RuleConstrucaoRegistro);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(353);
    match(LangParser::ID);
    setState(354);
    match(LangParser::ABRE);
    setState(363);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == LangParser::ID) {
      setState(355);
      campoConstruido();
      setState(360);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == LangParser::VIRGULA) {
        setState(356);
        match(LangParser::VIRGULA);
        setState(357);
        campoConstruido();
        setState(362);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
    }
    setState(365);
    match(LangParser::FECHA);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CampoConstruidoContext ------------------------------------------------------------------

LangParser::CampoConstruidoContext::CampoConstruidoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* LangParser::CampoConstruidoContext::ID() {
  return getToken(LangParser::ID, 0);
}

tree::TerminalNode* LangParser::CampoConstruidoContext::DOIS_PONTOS() {
  return getToken(LangParser::DOIS_PONTOS, 0);
}

LangParser::ExpressaoContext* LangParser::CampoConstruidoContext::expressao() {
  return getRuleContext<LangParser::ExpressaoContext>(0);
}


size_t LangParser::CampoConstruidoContext::getRuleIndex() const {
  return LangParser::RuleCampoConstruido;
}


std::any LangParser::CampoConstruidoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<LangVisitor*>(visitor))
    return parserVisitor->visitCampoConstruido(this);
  else
    return visitor->visitChildren(this);
}

LangParser::CampoConstruidoContext* LangParser::campoConstruido() {
  CampoConstruidoContext *_localctx = _tracker.createInstance<CampoConstruidoContext>(_ctx, getState());
  enterRule(_localctx, 66, LangParser::RuleCampoConstruido);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(367);
    match(LangParser::ID);
    setState(368);
    match(LangParser::DOIS_PONTOS);
    setState(369);
    expressao();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void LangParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  langParserInitialize();
#else
  ::antlr4::internal::call_once(langParserOnceFlag, langParserInitialize);
#endif
}
