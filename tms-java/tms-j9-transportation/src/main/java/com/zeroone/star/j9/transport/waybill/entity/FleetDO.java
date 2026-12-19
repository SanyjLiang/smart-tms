package com.zeroone.star.j9.transport.waybill.entity;

import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.time.LocalDateTime;

/**
 * 车队表数据对象。
 */
@Getter
@Setter
@TableName("t_fleet")
public class FleetDO {
    @TableId("fleet_id")
    private Long fleetId;
    private Long enterpriseId;
    private String shorthandCode;
    private String fleetName;
    private String captainName;
    private String captainPhone;
    private String captainIdCard;
    private String captainIdCardFrontPic;
    private String captainIdCardBackPic;
    private String province;
    private String provinceName;
    private String city;
    private String cityName;
    private String district;
    private String districtName;
    private Long managerId;
    private String remark;
    private Integer auditStatus;
    private String auditRemark;
    private Boolean deletedFlag;
    private Long createUserId;
    private String createUserName;
    private Long updateUserId;
    private String updateUserName;
    private LocalDateTime updateTime;
    private LocalDateTime createTime;
}
