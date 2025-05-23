/*------------------------------------------------------
                app层的电机库驱动函数
@brief functions:
.
.
.
.
@attention:

@auther:LWH Cherno
--------------------------------------------------------*/
#include <main.h>
#include "motor_driver.h"

//=====================================================================================================
motor_data_t motor_data;

//pid buf
static const float rm3508_speed_pid_buf[3] = {M3505_MOTOR_SPEED_PID_KP, M3505_MOTOR_SPEED_PID_KI, M3505_MOTOR_SPEED_PID_KD};

//
static const float rm6020_position_pid_buf[3] = {PITCH_POSITION_PID_KP, PITCH_POSITION_PID_KI, PITCH_POSITION_PID_KD};

//
static const float 

/*-----------------base init functions
--------------------------------------------------------
@brief:
*/
//
void motor_init()
{
    //get motor measure and pid init
    for (motor_index_e index = RM3508_1; index < RM3508_4; index++)
    {
        motor_data.RM3508_measure[index] = p_get_chassis_motor_point(index);
        PID_init(&motor_data.rm3508_speed_pid[index], PID_POSITION, rm3508_speed_pid_buf, M3505_MOTOR_SPEED_PID_MAX_OUT, M3505_MOTOR_SPEED_PID_MAX_IOUT);
    }

    motor_data.RM6020_measure[RM6020_pitch] = p_get_pitch_motor_point();
    PID_init(&motor_data.rm6020_positon_pid[RM6020_pitch], PID_POSITION, rm6020_position_pid_buf, YAW_SPEED_PID_MAX_OUT,);

    motor_data.RM6020_measure[RM6020_yaw] = p_get_yaw_motor_point();




    motor_data.RM2006_measure[RM2006_trigger] = p_get_trigger_motor_point();

    
    

}
/*-----------------app functions
--------------------------------------------------------
@brief:
*/
// 3508电机速度pid计算
void rm3508_speed_cmd(motor_index_e index,float velocity)
{
    if (index != RM3508_1 || index != RM3508_2 || index != RM3508_3 || index != RM3508_4)
        return;
    switch (index)
    {
    case RM3508_1:
        PID_calc(&motor_data.rm3508_speed_pid[RM3508_1], motor_data.RM3508_measure[RM3508_1]->speed_rpm * M3508_MOTOR_RPM_TO_VECTOR, velocity);
        CAN_cmd_chassis(motor_data.rm3508_speed_pid[RM3508_1].out, 0, 0, 0);
        break;
    case RM3508_2:
        PID_calc(&motor_data.rm3508_speed_pid[RM3508_2], motor_data.RM3508_measure[RM3508_2]->speed_rpm * M3508_MOTOR_RPM_TO_VECTOR, velocity);
        CAN_cmd_chassis(0,motor_data.rm3508_speed_pid[RM3508_2].out, 0, 0);
        break;
    case RM3508_3:
        PID_calc(&motor_data.rm3508_speed_pid[RM3508_3], motor_data.RM3508_measure[RM3508_3]->speed_rpm * M3508_MOTOR_RPM_TO_VECTOR, velocity);
        CAN_cmd_chassis(0, 0, motor_data.rm3508_speed_pid[RM3508_3].out, 0);
        break;
    case RM3508_4:
        PID_calc(&motor_data.rm3508_speed_pid[RM3508_4], motor_data.RM3508_measure[RM3508_4]->speed_rpm * M3508_MOTOR_RPM_TO_VECTOR, velocity);
        CAN_cmd_chassis(0, 0, 0, motor_data.rm3508_speed_pid[RM3508_4].out);
        break;
    default:
        break;
        }
}

//
void rm3508_position_cmd(motor_index_e index, float angle)
{
    /*0~8191是转子对应的0~360度的范围，如果以一阶线性关系来看y=kx*/
    angle = angle*1.0;

    if (index != RM3508_1 || index != RM3508_2 || index != RM3508_3 || index != RM3508_4)
        return;
    switch (index)
    {
    case RM3508_1:
        PID_calc(&motor_data.rm3508_positon_pid[RM3508_1], motor_data.RM3508_measure[RM3508_1]->ecd,angle);

        break;
    case RM3508_2:
        PID_calc(&motor_data.rm3508_positon_pid[RM3508_2], motor_data.RM3508_measure[RM3508_2]->ecd, angle);
        break;
    case RM3508_3:
        PID_calc(&motor_data.rm3508_positon_pid[RM3508_3], motor_data.RM3508_measure[RM3508_3]->ecd, angle);
        break;
    case RM3508_4:
        PID_calc(&motor_data.rm3508_positon_pid[RM3508_4], motor_data.RM3508_measure[RM3508_4]->ecd, angle);
        break;
    default:
        break;
    }
}

//
void rm6020_position_cmd(motor_index_e index, float velocity)
{
    if (index != RM6020_yaw || index != RM6020_pitch)
        
    switch (index)
    {
    case /* constant-expression */:
        /* code */
        break;
    
    default:
        break;
    }
}

//
void rm_6020_speed_cmd(motor_index_e index,float angle)
{
    if (index != RM6020_yaw || index != RM6020_pitch)
        return;
       
}

//=====================================================================================================

/*-----------------XXX task functions
--------------------------------------------------------
@brief:
*/
//





/*-----------------XXX API_c
--------------------------------------------------------
@brief:
*/
//

/*------------------------end-------------------------*/
