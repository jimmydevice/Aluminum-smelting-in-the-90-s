/*-- The list of 5B module types */
struct umac_module_types {
   unsigned short mod_no ;  /* Module number */
   char im_range[40] ;      /* Module description */
   char mod_name[20] ;      /* Module code */
} ;


/*-- Description of a channel attribute */
struct defined_module_types {
    unsigned short logical_channel ;  /* Logical channel */
    unsigned short plugno ;   /* Plug number */
    unsigned short io_conversion ;  /* Filter precision/conversion */
    char userd[20] ;  /* user description for channel useage */
    unsigned short delay ;  /* delay before scann this channel */
    float   scale;  /* Adjust the value by a multiplication factor */
    float   offset; /* Adjust the value by an addition value */
    unsigned short format;  /* Format used on the MMAC's display */
} ;



/* Each plug number maps into a table */
struct defined_plug_types {
    unsigned short plugno ;  /* Plug number that matches above */
    unsigned short board_number ; /* Board number on MMac */
    unsigned short physical_position ;  /* Physical pos on MMAC board */
    unsigned short module_index ;  /* Index into the 5B module list */
} ;


/*-- The summarized types as above defined in the one structure */
struct module_type_info {
    unsigned short num_modtypes_defined ;  /* Max Number of modules */
    struct defined_plug_types def_plugtypes[MAX_PCCHANS] ;
    struct defined_module_types def_modtypes[MAX_PCCHANS] ;
} ;

