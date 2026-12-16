/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
    char *P;
    unsigned int Pos, Len, field_length, field_prec;
    unsigned int FillZero;
    unsigned int Leftjust;
    char SetSign;
    unsigned int Variable;

    Pos = 0;
#if (MAX_DEBUG_MESSAGE_LEN < 127)
    #error MAX_DEBUG_MESSAGE_LEN zu klein ( <127 )!!!! 
#endif
#if !defined(DEBUG_PRINTF_ROUTE)
    #define DEBUG_PRINTF_ROUTE 0
#endif
    while(*format) {
        if(Pos >= _MAX_DEBUG_MESSAGE_LEN - 66) {
            *(DebugData + Pos) = '\0';
            if (output == BUFFER_OUT)
                return Pos;
            else {
                sio_puts(DebugData);
                Pos = 0;
            }
        }

        switch(*format) {
            case '\b':
                if(Pos) Pos--;
                break;
            case '\t':  /*--- tab size 4 ---*/
                while(Pos & 0x03)
                    *(DebugData + Pos++) = ' ';
                break;
            case '%':
                /*---------------------------------------------------------------------*\
                    %[0]4[l]d
                \*---------------------------------------------------------------------*/
                format++;
                field_length = 0;
                field_prec   = 0; 
                Leftjust     = FALSE; 
                SetSign      = 0;
                FillZero     = FALSE;

                while (
                       (*format == '-') || 
                       (*format == '+') || 
                       (*format == ' ') || 
                       (*format == '0') || 
                       (*format == '#') || 
                       (*format == ':')
                      ) {
                    if(*format == '-') { /*--- linkssbündig, oder reverse ---*/
                        Leftjust = TRUE;
                        format++;
                    }
                    if(*format == ' ') { /*--- space als positives vorzeichen (int) ---*/
                        if (SetSign == 0) SetSign = ' ';
                        format++;
                    }
                    if(*format == '+') { /*--- vorzeichen (int) immer ---*/
                        SetSign = '+';
                        format++;
                    }
                    if(*format == '0') { /*--- mit führenden nullen ---*/
                        format++;
                        if (Leftjust == FALSE) FillZero = TRUE;
                    } 
                    if(*format == '#') {
                        SetSign = '0';
                        format++;
                    }
                    if(*format == ':') {
                        SetSign = ':';
                        format++;
                    }
                }
                if (*format == '*') {
                    format++;
                    field_length = (va_arg(marker, int));
                } else if(*format >= '0' && *format <= '9') { /*--- mindestanzahl der zahllänge ---*/
                    field_length = atoi(format);
                    while(*format >= '0' && *format <= '9') {
                        format++;
                    }
                }
                if(*format == '.') { /*--- ignorieren ---*/
                    format++;
                    if (*format == '*') {
                        format++;
                        field_prec = (va_arg(marker, int));
                    } else {
                        field_prec = atoi(format);
                        while(*format >= '0' && *format <= '9') {
                            format++;
                        }
                    }
                }
                switch(*format) {
                    case 'F':
                    case 'N':
                    case 'l':
                    case 'h':
                        /*--- NextIsLong = FALSE; ---*/
                        format++;
                        break;
                    /*--- case 'L': ---*/
                        /*--- NextIsLong = TRUE; ---*/
                        /*--- format++; ---*/
                        /*--- break; ---*/
                }
                if ((field_prec > field_length) && (*format != 's')) {
                     field_length = field_prec; 
                }
                switch(*format) {
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case '%':
                        *(DebugData + Pos) = '%';
                        Pos++;
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'n':
                        *((unsigned int *)(va_arg(marker, void *))) = Pos;
                        format++;
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'c':
                        *(DebugData + Pos) = (unsigned char)(va_arg(marker, int));
                        Pos++;
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'u':
                        {
                            char Data[24];
                            if(SetSign != 0) {
                                *(DebugData + Pos) = SetSign;
                                Pos++;
                            }
                            itoa(va_arg(marker, int), Data, 10);
                            Len = strlen(Data);
                            if(Leftjust == TRUE) { /*--- linksbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                            while(field_length > Len) {
                                if(FillZero && (Leftjust == FALSE))
                                    *(DebugData + Pos) = '0';
                                else
                                    *(DebugData + Pos) = ' ';
                                Pos++;
                                field_length--;
                            }
                            if(Leftjust == FALSE) { /*--- rechtsbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'i':
                    case 'd':
                        {
                            char Data[24];
                            Variable = va_arg(marker, int);
                            if((signed int)Variable < 0) {
                                *(DebugData + Pos) = '-';
                                Variable = (unsigned int)(0 - (signed int)Variable);
                                Pos++;
                            } else {
                                if(SetSign != 0) {
                                    *(DebugData + Pos) = SetSign;
                                    Pos++;
                                }
                            }
                            itoa((unsigned int)Variable, Data, 10);
                            Len = strlen(Data);
                            if(Leftjust == TRUE) { /*--- linksbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                            while(field_length > Len) {
                                if(FillZero && (Leftjust == FALSE))
                                    *(DebugData + Pos) = '0';
                                else
                                    *(DebugData + Pos) = ' ';
                                Pos++;
                                field_length--;
                            }
                            if(Leftjust == FALSE) { /*--- rechtsbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'b':
                        {
                            char Data[66];
                            /*--- if(NextIsLong == TRUE) { ---*/
                                /*--- i64toa(va_arg(marker, _INT64), Data, 2); ---*/
                            /*--- } else { ---*/
                                itoa(va_arg(marker, int), Data, 2);
                            /*--- } ---*/
                            Len = strlen(Data);
                            if(Leftjust == TRUE) { /*--- linksbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                            while(field_length > Len) {
                                if(FillZero && (Leftjust == FALSE))
                                    *(DebugData + Pos) = '0';
                                else
                                    *(DebugData + Pos) = ' ';
                                Pos++;
                                field_length--;
                            }
                            if(Leftjust == FALSE) { /*--- rechtsbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'o':
                        {
                            char Data[(64 + 2) / 3 + 3]; /*--- maxinal le stellen einer 64 Bit oktalzahl + 3 ---*/
                            if (SetSign == '0') {
                                Data[0] = SetSign;
                                P = Data + 1;
                            } else {
                                P = Data;
                            }
                            /*--- if(NextIsLong == TRUE) { ---*/
                                /*--- i64toa(va_arg(marker, _INT64), P, 8); ---*/
                            /*--- } else { ---*/
                                itoa(va_arg(marker, int), P, 8);
                            /*--- } ---*/
                            Len = strlen(Data);
                            if(Leftjust == TRUE) { /*--- linksbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                            while(field_length > Len) {
                                if(FillZero && (Leftjust == FALSE))
                                    *(DebugData + Pos) = '0';
                                else
                                    *(DebugData + Pos) = ' ';
                                Pos++;
                                field_length--;
                            }
                            if(Leftjust == FALSE) { /*--- rechtsbündig ---*/
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                        unsigned char Bytes[Count] Count default = 1
                    \*-----------------------------------------------------------------*/
                    case 'B': 
                        {
                            unsigned char *B;
                            char Hex[] = "0123456789ABCDEF";
                            B = (va_arg(marker, unsigned char *));
                            if (field_length == 0) field_length = 1;
                            if(Leftjust == TRUE) { /*--- reverse ---*/
                                B += field_length - 1;
                            }
                            while(field_length--) {
                                if(Pos >= _MAX_DEBUG_MESSAGE_LEN - 10) {
                                    *(DebugData + Pos) = '\0';

                                    /*--- Data OUT ---*/
                                    if (output == BUFFER_OUT)
                                        return Pos;
                                    else {
                                        sio_puts(DebugData);
                                        Pos = 0;
                                    }
                                }
                                if(SetSign == '0') {
                                    *(DebugData + Pos++) = '0';
                                    *(DebugData + Pos++) = 'x';
                                }
                                if(B == NULL) {
                                    *(DebugData + Pos++) = '(';
                                    *(DebugData + Pos++) = 'n';
                                    *(DebugData + Pos++) = 'u';
                                    *(DebugData + Pos++) = 'l';
                                    *(DebugData + Pos++) = 'l';
                                    *(DebugData + Pos++) = ')';
                                    break;
                                }
                                *(DebugData + Pos++) = Hex[*B >> 4];
                                *(DebugData + Pos++) = Hex[*B & 0x0F];
                                if(Leftjust == TRUE) { /*--- reverse ---*/
                                    B--;
                                } else {
                                    B++;
                                }
                                if(field_length) {
                                    if(SetSign == ':')
                                        *(DebugData + Pos++) = ':';
                                    else
                                        *(DebugData + Pos++) = ' ';
                                }
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 's':
                        P = (va_arg(marker, char *));
                        if(!P) P = "(null)";
                        if (field_prec == 0) field_prec = _MAX_DEBUG_MESSAGE_LEN - Pos - 2;
                        for (Len = 0; ((P[Len] != '\0') && (Len < field_prec)); ) Len++;
                        if(Leftjust == TRUE) { /*--- linksbündig ---*/
                            memcpy(DebugData + Pos, P, Len);
                            Pos += Len;
                        }
                        while(field_length > Len) {
                            if(FillZero && (Leftjust == FALSE))
                                *(DebugData + Pos) = '0';
                            else
                                *(DebugData + Pos) = ' ';
                            Pos++;
                            field_length--;
                        }
                        if(Leftjust == FALSE) { /*--- rechtsbündig ---*/
                            memcpy(DebugData + Pos, P, Len);
                            Pos += Len;
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'p':
                    case 'P':
                        {
                            char Data[(64 + 3) / 4 + 2]; /*--- maxinale stellen einer 64 Bit hexzahl + 2 ---*/
                            /*--- if(NextIsLong == TRUE) { ---*/
                                /*--- _INT64 i64; ---*/
                                /*--- i64 = va_arg(marker, _INT64); ---*/
                                /*--- if(LL_CMP_EQUAL(i64, LL_NULL)) ---*/
                                    /*--- strcpy(Data, "(null)"); ---*/
                                /*--- else ---*/
                                    /*--- i64toa(i64, Data, 16); ---*/
                            /*--- } else { ---*/
                                int i;
                                i = va_arg(marker, int);
                                if(i == 0)
                                    strcpy(Data, "(null)");
                                else
                                    itoa(i, Data, 16);
                            /*--- } ---*/
                            Len = strlen(Data);
                            if((Leftjust == TRUE) || (field_length <= Len)) { /*--- linksbündig ---*/
                                if (SetSign == '0') {
                                    *(DebugData + Pos++) = '0';
                                    *(DebugData + Pos++) = 'x';
                                } 
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                                while(field_length > Len) {
                                    *(DebugData + Pos++) = ' ';
                                    field_length--;
                                }
                            } else {
                                if(FillZero) {
                                    if (SetSign == '0') {
                                        /*--- field_length -= 2; ---*/
                                        *(DebugData + Pos++) = '0';
                                        *(DebugData + Pos++) = 'x';
                                    }
                                    while(field_length > Len) {
                                        *(DebugData + Pos++) = '0';
                                        field_length--;
                                    }
                                } else {
                                    /*--- if (SetSign == '0') { ---*/
                                        /*--- field_length -= 2; ---*/
                                    /*--- } ---*/
                                    while(field_length > Len) {
                                        *(DebugData + Pos++) = ' ';
                                        field_length--;
                                    }
                                    if (SetSign == '0') {
                                        *(DebugData + Pos++) = '0';
                                        *(DebugData + Pos++) = 'x';
                                    }
                                } 
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 'x':
                    case 'X':
                        {
                            char Data[(64 + 3) / 4 + 2]; /*--- maxinale stellen einer 64 Bit hexzahl + 2 ---*/
                            /*--- if(NextIsLong == TRUE) { ---*/
                                /*--- i64toa(va_arg(marker, _INT64), Data, 16); ---*/
                            /*--- } else { ---*/
                                itoa(va_arg(marker, int), Data, 16);
                            /*--- } ---*/
                            Len = strlen(Data);
                            if((Leftjust == TRUE) || (field_length <= Len)) { /*--- linksbündig ---*/
                                if (SetSign == '0') {
                                    *(DebugData + Pos++) = '0';
                                    *(DebugData + Pos++) = 'x';
                                } 
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                                while(field_length > Len) {
                                    *(DebugData + Pos++) = ' ';
                                    field_length--;
                                }
                            } else {
                                if(FillZero) {
                                    if (SetSign == '0') {
                                        /*--- field_length -= 2; ---*/
                                        *(DebugData + Pos++) = '0';
                                        *(DebugData + Pos++) = 'x';
                                    }
                                    while(field_length > Len) {
                                        *(DebugData + Pos++) = '0';
                                        field_length--;
                                    }
                                } else {
                                    /*--- if (SetSign == '0') { ---*/
                                        /*--- field_length -= 2; ---*/
                                    /*--- } ---*/
                                    while(field_length > Len) {
                                        *(DebugData + Pos++) = ' ';
                                        field_length--;
                                    }
                                    if (SetSign == '0') {
                                        *(DebugData + Pos++) = '0';
                                        *(DebugData + Pos++) = 'x';
                                    }
                                } 
                                memcpy(DebugData + Pos, Data, Len);
                                Pos += Len;
                            }
                        }
                        break;
                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    case 't': 
                        {
                            unsigned int Time = va_arg(marker, int);
                            *(DebugData + Pos++) = (char)0xAB;
                            *(DebugData + Pos++) = (char)(Time >> 0);
                            *(DebugData + Pos++) = (char)(Time >> 8);
                            *(DebugData + Pos++) = (char)(Time >> 16);
                            *(DebugData + Pos++) = (char)(Time >> 24);
                            *(DebugData + Pos++) = (char)0xBA;
                        }
                        break;

                    /*-----------------------------------------------------------------*\
                    \*-----------------------------------------------------------------*/
                    default:
                        *(DebugData + Pos) = *format;
                        Pos++;
                }
                /*--- NextIsLong = FALSE; ---*/
                break;
            default:
                *(DebugData + Pos) = *format;
                Pos++;
        }
        format++;        
    }

    if(Pos == 0) {
        /*--- Data OUT ---*/
        if (output == BUFFER_OUT)
            return Pos;
        else 
            return 0;
    }
    *(DebugData + Pos) = '\0';

    if (output != BUFFER_OUT)
        sio_puts(DebugData);

#undef DEBUG_PRINTF_ROUTE

#if defined(_MAX_DEBUG_MESSAGE_LEN)
#undef _MAX_DEBUG_MESSAGE_LEN
#endif /*--- #if defined(_MAX_DEBUG_MESSAGE_LEN) ---*/

