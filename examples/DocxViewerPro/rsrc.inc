; ============================================================================
; Word Viewer Pro — PE Resource Section (Multi-Resolution 7-Icon Suite)
; ============================================================================

include 'MACRO/RESOURCE.INC'

section '.rsrc' resource data readable
  directory 3, icons, 14, group_icons, 24, manifests

  resource icons,\
    1, 0409h, icon_data1,\
    2, 0409h, icon_data2,\
    3, 0409h, icon_data3,\
    4, 0409h, icon_data4,\
    5, 0409h, icon_data5,\
    6, 0409h, icon_data6,\
    7, 0409h, icon_data7

  resource group_icons,\
    1, 0409h, main_icon

  resource manifests,\
    1, 0409h, app_manifest

  align 4
  icon_data1 dd RVA ico_raw1, 795, 0, 0
  ico_raw1 file 'app_icon.ico':118, 795
  align 4

  icon_data2 dd RVA ico_raw2, 1334, 0, 0
  ico_raw2 file 'app_icon.ico':913, 1334
  align 4

  icon_data3 dd RVA ico_raw3, 1941, 0, 0
  ico_raw3 file 'app_icon.ico':2247, 1941
  align 4

  icon_data4 dd RVA ico_raw4, 3105, 0, 0
  ico_raw4 file 'app_icon.ico':4188, 3105
  align 4

  icon_data5 dd RVA ico_raw5, 4320, 0, 0
  ico_raw5 file 'app_icon.ico':7293, 4320
  align 4

  icon_data6 dd RVA ico_raw6, 9019, 0, 0
  ico_raw6 file 'app_icon.ico':11613, 9019
  align 4

  icon_data7 dd RVA ico_raw7, 19809, 0, 0
  ico_raw7 file 'app_icon.ico':20632, 19809
  align 4

  main_icon dd RVA grp_header, 6 + 7 * 14, 0, 0
  grp_header:
    dw 0, 1, 7
    file 'app_icon.ico':6, 12
    dw 1
    file 'app_icon.ico':22, 12
    dw 2
    file 'app_icon.ico':38, 12
    dw 3
    file 'app_icon.ico':54, 12
    dw 4
    file 'app_icon.ico':70, 12
    dw 5
    file 'app_icon.ico':86, 12
    dw 6
    file 'app_icon.ico':102, 12
    dw 7
  align 4

  app_manifest dd RVA manifest_raw, manifest_end - manifest_raw, 0, 0
  manifest_raw:
    db '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>', 13, 10
    db '<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">', 13, 10
    db '  <dependency>', 13, 10
    db '    <dependentAssembly>', 13, 10
    db '      <assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/>', 13, 10
    db '    </dependentAssembly>', 13, 10
    db '  </dependency>', 13, 10
    db '</assembly>', 13, 10
  manifest_end:
  align 4
