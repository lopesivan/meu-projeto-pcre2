`pcre/8.45` é a **PCRE clássica** (Perl Compatible Regular Expressions, C library) — não confundir com `pcre2`, que é a versão mais nova e com API diferente. Essa 8.x está em modo manutenção há anos; muita coisa migrou pra `pcre2`, mas ainda é bastante usada por dependência transitiva (nginx, alguns bindings antigos).

**Diferente do `xorg/system`/`gtk/system`:** este é um pacote real, compilado do zero pelo Conan via Autotools/CMake interno da própria PCRE, sem depender do que está instalado no sistema.

**Target gerado pelo CMakeDeps:**
```cmake
find_package(pcre REQUIRED)
target_link_libraries(app PRIVATE pcre::pcre)
```
(há também variante `pcre::pcrecpp` se você habilitar o wrapper C++ via opção `build_pcrecpp`, mas por padrão só a lib C é buildada)

**API básica:** `pcre_compile()` para compilar o regex, `pcre_exec()` para rodar contra uma string, com array de `ovector` pra capturar grupos.

**Ponto de atenção:** se não for compatibilidade legada específica, vale considerar `pcre2/10.x` no lugar — API mais moderna (`pcre2_compile`, `pcre2_match`), suporte a JIT mais robusto, e é o que projetos novos usam hoje.

Quer um exemplo mínimo com `pcre_compile`/`pcre_exec` (ex: extrair grupos de um regex numa string), ou prefere que eu monte já em cima do `pcre2`?

Confirmado por logs do conan-center: o target é `PCRE2::8BIT` (variante 8-bit, char padrão).Compila um regex com grupos nomeados (`(?<nome>...)`) e extrai as capturas via `pcre2_substring_get_byname`. Build:

```bash
conan install . --output-folder=build --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
./build/build/Release/regex_example
```

Saída esperada:
```
data  : 2026-08-01
hora  : 10:30:00
nivel : ERROR
msg   : falha ao conectar no host
```
