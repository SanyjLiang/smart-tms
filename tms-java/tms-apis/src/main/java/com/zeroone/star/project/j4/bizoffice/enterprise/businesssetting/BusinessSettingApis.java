package com.zeroone.star.project.j4.bizoffice.enterprise.businesssetting;

import com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting.BusinessSettingUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting.BusinessSettingQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingVO;

/**
 * <p>
 * 描述：业务设置接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
public interface BusinessSettingApis {

    /**
     * 获取业务设置
     * <p>按企业ID和设置key查询。contract_message_receiver表示合同到期提醒人，
     * receive_order_message_receiver表示应收账款提醒人。settingValue为员工ID字符串，
     * 多个ID用英文逗号分隔（如6,7），空字符串表示未选择提醒人。</p>
     * <p>成功响应固定包含code、message、data；未配置时明确返回data:null，
     * 不返回空对象。业务层需校验当前用户是否有权访问该企业。</p>
     * @param query 查询条件（企业ID + 业务设置key），由 Spring 从查询参数绑定并校验
     * @return 指定业务设置；未配置时data为null，已配置时为设置对象
     */
    JsonVO<BusinessSettingVO> queryBusinessSetting(BusinessSettingQuery query);

    /**
     * 保存业务设置
     * <p>按企业ID + 业务设置key保存设置内容：不存在时新增，已存在时覆盖更新</p>
     * <p>contract_message_receiver表示合同到期提醒人，receive_order_message_receiver表示应收账款提醒人。
     * settingValue为员工ID字符串，多个ID用英文逗号拼接（如6,7），传空字符串表示清空提醒人。
     * 企业ID需与当前登录员工所属企业一致。</p>
     * @param dto 业务设置数据，含企业ID、设置key及设置内容
     * @return 保存结果
     */
    JsonVO<String> modifyBusinessSetting(BusinessSettingUpdateDTO dto);
}
