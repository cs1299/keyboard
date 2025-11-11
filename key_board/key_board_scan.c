//
// Created by 47764 on 2025/11/10.
//

#include "key_board_scan.h"
uint8_t Key_row[1]={0x00};
uint8_t key_confirm;
char data[4];
void can_tx_msg(uint8_t* data,uint8_t len);
char KEY_ROW_SCAN(void)
{
    Key_row[0]=0;
    //读出行扫描状态
    Key_row[0] = (HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5))<<3;
    Key_row[0] = Key_row[0] | (HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)<<2);
    Key_row[0] = Key_row[0] | (HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)<<1);
    Key_row[0] = Key_row[0] | (HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4));

    if(Key_row[0] != 0x00)         //行扫描有变化，判断该列有按键按下
    {
        HAL_Delay(20);                    //消抖
        if(Key_row[0] != 0x00)
        {

            switch(Key_row[0])
            {
            case 0x08:         //1000 判断为该列第1行的按键按下
                return 1;
            case 0x04:         //0100 判断为该列第2行的按键按下
                return 2;
            case 0x02:         //0010 判断为该列第3行的按键按下
                return 3;
            case 0x01:         //0001 判断为该列第4行的按键按下
                return 4;
            case 0x03:         //0011
                return 5;
            case 0x05:         //0101
                return 6;
            case 0x06:         //0110
                return 7;
            case 0x09:         //1001
                return 9;
            case 0x0a:         //1010
                return 10;
            case 0x0c:         //1100
                return 12;
            case 0x0f:         //1111
                return 15;
            default :
                return 0;
            }
        }
        else return 0;
    }
    else return 0;
}

void KEY_SCAN(void)
{
    uint8_t times=0;

    char key_row_num=0;        //行扫描结果记录
    HAL_GPIO_WritePin(GPIOC,GPIO_PIN_12,GPIO_PIN_SET);
    if( (data[0]=KEY_ROW_SCAN()) != 0 )
    {
    }
    HAL_GPIO_WritePin(GPIOC,GPIO_PIN_12,GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
    if( (data[1]=KEY_ROW_SCAN()) != 0 )
    {
    }
    HAL_GPIO_WritePin(GPIOC,GPIO_PIN_12,GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
    if( (data[1]=KEY_ROW_SCAN()) != 0 )
    {
    }
    HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_SET);
    if( (data[2]=KEY_ROW_SCAN()) != 0 )
    {
    }
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_3,GPIO_PIN_RESET);

    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_SET);
    if( (data[3]=KEY_ROW_SCAN()) != 0 )
    {
    }
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_RESET);


}
void HW_KEY_FUNCTION(void)
{
    KEY_SCAN();
    can_tx_msg((uint8_t*)data,4);
}

void can_tx_msg(uint8_t* data,uint8_t len)
{
    CAN_TxHeaderTypeDef TxHeader;
    uint32_t TxMailbox;
    TxHeader.StdId = 0x321;
    TxHeader.ExtId = 0x00;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.DLC = len;
    TxHeader.TransmitGlobalTime = DISABLE;

    HAL_CAN_AddTxMessage(&hcan1, &TxHeader, data, &TxMailbox);
}
