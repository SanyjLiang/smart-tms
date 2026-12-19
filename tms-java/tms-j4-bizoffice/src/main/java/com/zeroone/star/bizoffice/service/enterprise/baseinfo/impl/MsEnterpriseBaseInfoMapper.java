package com.zeroone.star.bizoffice.service.enterprise.baseinfo.impl;

import com.zeroone.star.bizoffice.entity.enterprise.baseinfo.OaEnterpriseDO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseDomainDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseWebsiteDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Component;

/**
 * <p>
 * 描述：企业基础信息 DTO/DO/VO 转换组件
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Component
public class MsEnterpriseBaseInfoMapper {

    /**
     * OaEnterpriseDO 对象转换为 EnterpriseVO 对象（实体 -> 传输对象）。
     *
     * @param enterpriseDO 企业实体
     * @return 转换后的 EnterpriseVO 对象，入参为空时返回 null
     */
    public EnterpriseVO oaEnterpriseDOToEnterpriseVO(OaEnterpriseDO enterpriseDO) {
        if (enterpriseDO == null) {
            return null;
        }
        EnterpriseVO enterpriseVO = new EnterpriseVO();
        BeanUtils.copyProperties(enterpriseDO, enterpriseVO);
        return enterpriseVO;
    }

    /**
     * @param enterpriseDomainDTO 更新域名信息
     * @return 仅携带企业ID与域名的 OaEnterpriseDO 实体对象
     */
    public OaEnterpriseDO enterpriseDomainDtoToOaEnterpriseDo(EnterpriseDomainDTO enterpriseDomainDTO) {
        OaEnterpriseDO enterpriseDO = new OaEnterpriseDO();
        enterpriseDO.setEnterpriseId(enterpriseDomainDTO.getEnterpriseId());
        enterpriseDO.setDomainName(enterpriseDomainDTO.getDomainName());
        return enterpriseDO;
    }

    /**
     * @param enterpriseWebsiteDTO 更新站点描述
     * @return 仅携带企业ID与站点描述的 OaEnterpriseDO 实体对象
     */
    public OaEnterpriseDO enterpriseWebsiteDtoToOaEnterpriseDo(EnterpriseWebsiteDTO enterpriseWebsiteDTO) {
        OaEnterpriseDO enterpriseDO = new OaEnterpriseDO();
        enterpriseDO.setEnterpriseId(enterpriseWebsiteDTO.getEnterpriseId());
        enterpriseDO.setWebsiteDesc(enterpriseWebsiteDTO.getWebsiteDesc());
        return enterpriseDO;
    }
}
