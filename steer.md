# 底盘驱动器基于666项目的转向算法流程图

## 1. 流程图

~~~mermaid
graph TB
    start[开始]-->|编码器角度转换弧度制|cur_angle[当前角度*4]
    start-->|轮内电机求平均|cur_speed[当前速度*4]
    cur_angle-->|相似三角形算法|cur_center_angle[前轴中间角度]
    cur_center_angle-->|由目标角度进行PID调节|next_center_angle[pid后前轴中间角度]
    next_center_angle-->|三角函数|next_center_radius[前轴中心与瞬心的半径]
    cur_speed-->|由三角函数以及速度与瞬心半径正比|cur_center_speed[前轴中间速度]
    cur_center_speed-->|由目标速度进行PID调节|next_center_speed[pid后前轴中心速度]
    next_center_angle-->|+三角函数|next_center_l[瞬心到前轴中心距离在x轴映射]
    next_center_radius-->|+线性|next_center_l
    next_center_l-->|叠加中心到各轮距离在x轴映射|wheel_d[各轮到瞬心距离在x轴映射]
    next_center_radius-->|+线性|omega[瞬心角速度]
    next_center_speed-->|+线性|omega
    wheel_d-->|叠加各轮到瞬心距离在y轴映射|next_target_angle[各轮目标角度]
    next_target_angle-->|+三角函数|next_target_speed[各轮目标速度]
    omega-->|+线性|next_target_speed
    next_target_angle-->angle_ready{各轮角度超过阈值}
    angle_ready-->|yes|calc[由当前角度速度与目标角度速度计算电机速度]
    calc-->next_motor_speed[电机速度下发]
    angle_ready-->|no|is_cur_motor{是否为当前电机}
    is_cur_motor-->|no|motor_speed_zero[电机零速]
    is_cur_motor-->|yes|calc1[由当前角度和目标角度计算电机速度]
    calc1-->next_motor_speed
    motor_speed_zero-->next_motor_speed
~~~