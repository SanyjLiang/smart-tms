package com.zeroone.star.j9.transport.certificate.entity;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serializable;
import java.time.LocalDate;
import java.time.LocalDateTime;

/**
 * 到期证件（DO）
 * 对应表：t_expired_certificate
 * 业务板块：运输业务 / 到期证件
 *
 * 说明：本表是各类证件到期信息的汇总表，module_type + module_id + type 三者唯一，
 * 下游由各源表（司机、车辆、挂车、保险、合同）的数据汇总而来。
 *
 * @author fengyishi
 */
@Getter
@Setter
@TableName("t_expired_certificate")
public class ExpiredCertificateDO implements Serializable {

    private static final long serialVersionUID = 1L;

    /**
     * 到期证件ID
     * 表里 id 列是 bigint NOT NULL 且没有 AUTO_INCREMENT，所以用雪花ID由代码生成
     */
    @TableId(value = "id", type = IdType.ASSIGN_ID)
    private Long id;

    /**
     * 企业id（数据隔离字段，查询必须带上，避免越权）
     */
    private Long enterpriseId;

    /**
     * 模块类型：1-司机模块，2-货主模块，3-车辆模块，4-挂车模块
     */
    private Integer moduleType;

    /**
     * 模块业务id（司机id / 货主id / 车辆id / 挂车id）
     */
    private Long moduleId;

    /**
     * 模块业务名称（车牌号、司机姓名等，冗余存储，列表展示不用联表）
     */
    private String moduleName;

    /**
     * 证件类型：1-身份证，2-驾驶证，3-车辆行驶证，4-从业资格证，5-挂车行驶证，
     * 6-货主合同，7-司机合同，8-商业险，9-交强险，10-道路运输许可证，11-挂靠企业道运证
     */
    private Integer type;

    /**
     * 到期状态：0-已到期，3-3天内到期，7-7天内到期，15-15天内到期，30-30天内到期，99-未到期
     */
    private Integer status;

    /**
     * 到期时间（对应列 expired_time，类型 date）
     */
    private LocalDate expiredTime;

    /**
     * 备注
     */
    private String remark;

    /**
     * 创建时间（列有 DEFAULT CURRENT_TIMESTAMP，代码里也显式赋值，两边都不依赖对方）
     */
    private LocalDateTime createTime;

    /**
     * 更新时间（列有 ON UPDATE CURRENT_TIMESTAMP，更新时代码里也显式赋值）
     */
    private LocalDateTime updateTime;
}
