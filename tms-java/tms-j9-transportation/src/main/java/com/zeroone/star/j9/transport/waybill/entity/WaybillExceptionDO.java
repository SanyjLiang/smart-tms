package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableLogic;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;
import lombok.ToString;

import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * 运单异常表对应的数据库对象。
 *
 * @author L
 */
@Getter
@Setter
@ToString
@TableName("t_waybill_exception")
public class WaybillExceptionDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /** 异常ID */
    @TableId(value = "exception_id", type = IdType.ASSIGN_ID)
    private Long exceptionId;

    /** 运单ID */
    private Long waybillId;

    /** 异常类型：10装货地点位置异常，20卸货地点位置异常 */
    private Integer exceptionType;

    /** 异常描述 */
    private String exceptionMessage;

    /** 删除状态：0未删除，1已删除 */
    @TableLogic(value = "0", delval = "1")
    private Integer deletedFlag;

    /** 创建人类型，具体编码按项目业务约定 */
    private Integer createUserType;

    /** 创建人ID */
    private Long createUserId;

    /** 创建人名称 */
    private String createUserName;

    /** 创建时间 */
    private LocalDateTime createTime;

    /** 更新时间 */
    private LocalDateTime updateTime;
}