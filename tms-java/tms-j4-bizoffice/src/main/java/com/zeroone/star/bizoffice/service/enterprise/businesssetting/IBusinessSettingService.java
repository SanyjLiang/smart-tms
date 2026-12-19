package com.zeroone.star.bizoffice.service.enterprise.businesssetting;

import com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting.BusinessSettingUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting.BusinessSettingQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingVO;

/**
 * <p>
 * 描述：企业业务设置服务
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface IBusinessSettingService {

    /**
     * 按企业和设置key查询业务设置
     * @param query 查询条件
     * @return 业务设置，未配置时返回null
     */
    BusinessSettingVO getBusinessSetting(BusinessSettingQuery query);

    /**
     * 按企业 + 设置key保存业务设置：不存在时新增，已存在时覆盖更新
     * @param dto 业务设置数据，settingValue为空字符串表示清空内容
     * @return 是否保存成功
     */
    boolean saveBusinessSetting(BusinessSettingUpdateDTO dto);
}
