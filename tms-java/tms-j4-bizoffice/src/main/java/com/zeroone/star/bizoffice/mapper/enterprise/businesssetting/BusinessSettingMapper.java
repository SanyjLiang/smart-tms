package com.zeroone.star.bizoffice.mapper.enterprise.businesssetting;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.bizoffice.entity.enterprise.businesssetting.OaEnterpriseBusinessSettingDO;
import org.apache.ibatis.annotations.Param;
import org.apache.ibatis.annotations.Select;

import java.util.List;

/**
 * <p>
 * 描述：企业业务设置数据访问接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface BusinessSettingMapper extends BaseMapper<OaEnterpriseBusinessSettingDO> {

    /**
     * 按企业和key查询设置，最多取两条用于检查重复配置
     * @param enterpriseId 企业ID
     * @param settingKey 业务设置key
     * @return 设置记录
     */
    @Select("""
            SELECT business_setting_id, enterprise_id, setting_name, setting_key,
                   setting_value, remark, update_time, create_time
            FROM t_oa_enterprise_business_setting
            WHERE enterprise_id = #{enterpriseId} AND setting_key = #{settingKey}
            LIMIT 2
            """)
    List<OaEnterpriseBusinessSettingDO> selectByEnterpriseAndKey(
            @Param("enterpriseId") Long enterpriseId, @Param("settingKey") String settingKey);
}
