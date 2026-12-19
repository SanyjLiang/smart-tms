package com.zeroone.star.bizoffice.entity.enterprise.businesssetting;

import com.baomidou.mybatisplus.annotation.IdType;
import com.baomidou.mybatisplus.annotation.TableId;
import com.baomidou.mybatisplus.annotation.TableName;
import lombok.Getter;
import lombok.Setter;

import java.io.Serial;
import java.io.Serializable;
import java.time.LocalDateTime;

/**
 * <p>
 * 描述：OA企业业务设置
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Getter
@Setter
@TableName("t_oa_enterprise_business_setting")
public class OaEnterpriseBusinessSettingDO implements Serializable {

    @Serial
    private static final long serialVersionUID = 1L;

    /**
     * 业务设置ID
     */
    @TableId(value = "business_setting_id", type = IdType.ASSIGN_ID)
    private Long businessSettingId;

    /**
     * 企业ID
     */
    private Long enterpriseId;

    /**
     * 业务设置名称
     */
    private String settingName;

    /**
     * 业务设置key
     */
    private String settingKey;

    /**
     * 业务设置内容，保持数据库原有格式
     */
    private String settingValue;

    /**
     * 备注
     */
    private String remark;

    /**
     * 上次修改时间
     */
    private LocalDateTime updateTime;

    /**
     * 创建时间
     */
    private LocalDateTime createTime;
}
