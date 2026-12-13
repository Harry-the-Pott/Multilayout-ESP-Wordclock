#pragma once

#include "ClockType.hpp"

/*
 *                 Layout Front
 *                      COL
 *       5 4 3 2 1 X 9 8 7 6 5 4 3 2 1 0
 * ROW + - - - - - - - - - - - - - - - -
 *  0  | ● E S H I S T W L A N Z E I T ●
 *  1  | Z W A N Z I G H A L B O Z E H N
 *  2  | F Ü N F V I E R T E L T N A C H
 *  3  | V O R E H A L B D Z E H N E L F
 *  4  | Z W E I D R E I N E U N V I E R
 *  5  | A C H T E I N S E C H S F Ü N F
 *  6  | S I E B E N Z W Ö L F T A U H R
 *  7  | ● N A S S G W A R M P K A L T ●
 */

class DE16x8VertCorner_t : public ClockType {
public:
    virtual LanguageAbbreviation usedLang() override {
        return LanguageAbbreviation::DE;
    };

    //------------------------------------------------------------------------------

    // setFrontMatrixPixel() is inherited from ClockType: this layout used to
    // carry a byte-identical copy, which would bypass the base class bounds
    // check.

    //------------------------------------------------------------------------------
    virtual void setFrontMatrixPixel(const int row, const int col,
                                        bool state = true) {
            if (state) {
                frontMatrix[row] |= 1UL << col;
            } else {
                frontMatrix[row] &= ~(1UL << col);
            }
        }


    virtual uint16_t getFrontMatrixIndex(uint8_t row, uint8_t col) override {
        uint8_t newColsWordMatrix = colsWordMatrix();
        uint16_t numPixelsWordMatrix = rowsWordMatrix() * colsWordMatrix();

        if (G.buildTypeDef == BuildTypeDef::DoubleResM1) {
            newColsWordMatrix = 2 * colsWordMatrix() - 1;
            numPixelsWordMatrix = rowsWordMatrix() * newColsWordMatrix;
            col *= 2;
            }

            uint16_t returnValue =
            row + rowsWordMatrix() * (newColsWordMatrix - 1 - col);

            if (returnValue > numPixelsWordMatrix) {
            Serial.println(
            "[ERROR] getFrontMatrixIndex() returnValue out of Bounds");
            }
    
        return checkedFrontMatrixIndex(returnValue, numPixelsWordMatrix);
    };

    //------------------------------------------------------------------------------

    virtual uint8_t rowsWordMatrix() override { return 8; };

    //------------------------------------------------------------------------------

    virtual uint8_t colsWordMatrix() override { return 16; };

    //------------------------------------------------------------------------------

    virtual bool hasLed4x() override { return false; }

    //------------------------------------------------------------------------------

    virtual bool supportsSecondsFrame() override { return false; }

    //------------------------------------------------------------------------------

    virtual bool hasMinuteInWords() override { return true; }

    //------------------------------------------------------------------------------
    virtual const void getMinuteArray(uint16_t *returnArr, uint8_t col) {
            for (uint8_t i = 0; i < 4; i++) {
                returnArr[i] = 256 + i;
            }
        };
    void drawWord(FrontWord word) override {
        switch (word) {

        case FrontWord::es_ist:
            // Es
            setFrontMatrixWord(0, 13, 14);
            // Ist
            setFrontMatrixWord(0, 9, 11);
            break;

        case FrontWord::nach:
        case FrontWord::v_nach:
            setFrontMatrixWord(2, 0, 3);
            break;

        case FrontWord::vor:
        case FrontWord::v_vor:
            setFrontMatrixWord(3, 13, 15);
            break;

        case FrontWord::viertel:
            setFrontMatrixWord(2, 5, 11);
            break;

        case FrontWord::min_5:
            setFrontMatrixWord(2, 12, 15);
            break;

        case FrontWord::min_10:
            setFrontMatrixWord(1, 0, 3);
            break;

        case FrontWord::min_20:
            setFrontMatrixWord(1, 9, 15);
            break;

        case FrontWord::halb:
            setFrontMatrixWord(3, 8, 11);
            break;

        case FrontWord::eins:
            setFrontMatrixWord(5, 8, 11);
            break;

        case FrontWord::uhr:
            setFrontMatrixWord(6, 0, 2);
            break;

        case FrontWord::hour_1:
            setFrontMatrixWord(4, 7, 9);
            break;

        case FrontWord::hour_2:
            setFrontMatrixWord(4, 12, 15);
            break;

        case FrontWord::hour_3:
            setFrontMatrixWord(4, 8, 11);
            break;

        case FrontWord::hour_4:
            setFrontMatrixWord(4, 0, 3);
            break;

        case FrontWord::hour_5:
            setFrontMatrixWord(5, 0, 3);
            break;

        case FrontWord::hour_6:
            setFrontMatrixWord(5, 4, 8);
            break;

        case FrontWord::hour_7:
            setFrontMatrixWord(6, 10, 15);
            break;

        case FrontWord::hour_8:
            setFrontMatrixWord(5, 12, 15);
            break;

        case FrontWord::hour_9:
            setFrontMatrixWord(4, 4, 7);
            break;

        case FrontWord::hour_10:
            setFrontMatrixWord(3, 3, 6);
            break;

        case FrontWord::hour_11:
            setFrontMatrixWord(3, 0, 2);
            break;

        case FrontWord::hour_12:
            setFrontMatrixWord(6, 5, 9);
            break;

        case FrontWord::m_num1:
            setFrontMatrixWord(0, 15, 15);
            break;

        case FrontWord::m_num2:
            setFrontMatrixWord(0, 15, 15);
            setFrontMatrixWord(7, 15, 15);
            break;

        case FrontWord::m_num3:
            setFrontMatrixWord(0, 15, 15);
            setFrontMatrixWord(7, 15, 15);
            setFrontMatrixWord(7, 0, 0);
            break;

        case FrontWord::m_num4:
            setFrontMatrixWord(0, 15, 15);
            setFrontMatrixWord(7, 15, 15);
            setFrontMatrixWord(7, 0, 0);
            setFrontMatrixWord(0, 0, 0);
            break;

        case FrontWord::YOGATIME:
            setFrontMatrixWord(7, 1, 4);
            setFrontMatrixWord(7, 6, 9);
            break;

         case FrontWord::NINA:
            setFrontMatrixWord(7, 11, 14);
            break;
        default:
            break;
        };
    };
};

DE16x8VertCorner_t _de16x8vertcorner;
