@echo off
cl /nologo /LD /O2 /MT /EHa skyfix.cpp /Fe:skyfix.asi user32.lib
pause
