
idf_component_register(
    SRCS    fusion/Fusion/FusionAhrs.c 
            fusion/Fusion/FusionCompass.c  
            fusion/Fusion/FusionOffset.c 
    INCLUDE_DIRS "." "fusion/Fusion/"
)


component_compile_options(-ffast-math -O3 -Wno-error=missing-braces -Wno-missing-braces)