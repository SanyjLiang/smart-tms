package com.zeroone.star.bizoffice.service.enterprise.baseinfo;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.bizoffice.entity.enterprise.baseinfo.OaEnterpriseDO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseUpdateDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;

/**
 * <p>
 * 描述：企业基础信息 服务类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
public interface IEnterpriseBaseInfoService extends IService<OaEnterpriseDO> {

    /**
     * 查询企业基础信息
     *
     * @param enterpriseId 企业ID
     * @return 企业基础信息，不存在时返回 null
     */
    EnterpriseVO queryEnterprise(Long enterpriseId);

    /**
     * 更新企业基础信息
     *
     * @param enterpriseUpdateDTO 企业信息修改数据
     * @return 是否更新成功
     */
    boolean updateEnterprise(EnterpriseUpdateDTO enterpriseUpdateDTO);
}
