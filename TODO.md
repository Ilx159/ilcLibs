# TODO — ILC Libs

## Bugs

### ilcArray.h
- [x] `name##ArrAssign`: `arr->data = realloc(...)` sem ponteiro temporário — se `realloc` falhar, o ponteiro original é perdido

### ilcDir.h
- [x] `dirList`: `archives.itensPaths = realloc(...)` sem ponteiro temporário
- [x] `dirListRecursive`: `list.itensPaths = realloc(...)` sem ponteiro temporário
- [x] `dirOpen`: `dir.path = (char *)path` — cast desnecessário de `const char *`

### ilcFile.h
- [ ] `fileOpen`: `exit(EXIT_FAILURE)` se o arquivo não existir — deveria retornar erro
- [x] `cFileRead`/`cFileWrite` (macros): `fwrite` com condição invertida (exit no sucesso); `fileCopy` usava `dest` em vez de `new_path`

### ilcString.h
- [x] `strAppend`: `str1->data = realloc(...)` sem ponteiro temporário
- [x] `strTrim`: `end = strlen(str->data) - 1` — underflow se string vazia
- [x] `strTrim`: `isspace(str->data[start])` sem cast `(unsigned char)` — UB para chars negativos
- [ ] `strSplit`: VLA na stack (`size_t positions[str->length / 2]`) — risco de stack overflow, refazer usando malloc

### ilcToml.h
- [x] `_trim`: `isspace` sem cast `(unsigned char)` — cast estava no retorno, não no argumento
- [x] `tomlOpen`: buffer overflow na alocação de chunks (inicializava com malloc de 1 chunk, depois escrevia no chunk 1 sem realocar)
- [ ] `tomlOpen`: `exit(EXIT_FAILURE)` em erro de fopen — deveria retornar erro

## Novas libs

- [ ] Criar `ilcError.h` — lib de tratamento de erros (códigos de erro, mensagens, propagação)
- [ ] Criar `ilcProcess.h` — execução de processos com captura de retorno


