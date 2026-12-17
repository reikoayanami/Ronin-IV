# RKO (10/12/26 13:54) — T9.17 (B): la LiveArea de la app scon4 (SCON40000): los FILE del .vpk. Lo incluye app.cmake (de A) y lo pone en su
# vita_create_vpk. Los PNG (8 bits indexados) y template.xml salen de tools/vita/livearea.py (diseño propio o imágenes del usuario) y se
# comprueban con tools/vita/livearea_chk.py (también el param.sfo del .vpk: TITLE_ID y ATTRIBUTE2=12).
set(_la ${CMAKE_CURRENT_SOURCE_DIR}/sce_sys)
set(SCON4_APP_LIVEAREA
  FILE ${_la}/icon0.png sce_sys/icon0.png
  FILE ${_la}/pic0.png sce_sys/pic0.png
  FILE ${_la}/livearea/contents/bg.png sce_sys/livearea/contents/bg.png
  FILE ${_la}/livearea/contents/startup.png sce_sys/livearea/contents/startup.png
  FILE ${_la}/livearea/contents/template.xml sce_sys/livearea/contents/template.xml)
unset(_la)
