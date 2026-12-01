ENTRY(Reset_Handler)

/*חישוב של ראש המחסנית, חייב לשבת בכתובת הכי גבוהה כי המחסנית יורדת למטה*/
_estack = ORIGIN(RAM) + LENGTH(RAM);

MEMORY
{
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 96K
}

SECTIONS
{
  /* 1. טבלת וקטורי הפסיקות - חייבת לשבת בבית הראשון של ה-Flash */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } >FLASH

  /* 2. קוד התוכנית (.text) וקבועים (.rodata) */
  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)
    *(.rodata)
    *(.rodata*)
    . = ALIGN(4);
    _etext = .;
  } >FLASH

  /* שמירת הכתובת הפיזית ב-Flash שבה יאוחסנו ערכי האתחול של .data */
  _sidata = LOADADDR(.data);

  /* 3. משתנים גלובליים/סטטיים מאותחלים (מועתקים ל-RAM בעלייה) */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } >RAM AT> FLASH

  /* 4. משתנים גלובליים/סטטיים לא מאותחלים (מאופסים ל-0 ב-RAM בעלייה) */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } >RAM
}