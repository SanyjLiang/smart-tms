package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.math.BigDecimal;
import java.time.LocalDateTime;

/** 柜型基础资料。 */
@Getter
@Setter
@TableName("t_material_cabinet")
public class MaterialCabinetDO {
    @TableId(value = "cabinet_id", type = IdType.ASSIGN_ID)
    private Long cabinetId;

    private String cabinetName;
    private Long enterpriseId;
    private BigDecimal tare;
    private Boolean defaultFlag;
    private Boolean disabledFlag;

    @TableLogic(value = "0", delval = "1")
    private Boolean deletedFlag;

    private Long createUserId;
    private String createUserName;
    private LocalDateTime createTime;
    private LocalDateTime updateTime;
}
