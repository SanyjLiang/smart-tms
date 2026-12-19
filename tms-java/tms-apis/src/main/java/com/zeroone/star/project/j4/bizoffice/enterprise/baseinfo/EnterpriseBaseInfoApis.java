package com.zeroone.star.project.j4.bizoffice.enterprise.baseinfo;

import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseDomainDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseUpdateDTO;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseWebsiteDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;

public interface EnterpriseBaseInfoApis {


    /**
     * 接口功能：更新域名
     * <p>按企业ID更新企业可访问域名，多个域名用英文逗号分隔；已有域名会被整体覆盖</p>
     * 典型的分层配合：入参 EnterpriseDomainDTO，返回 JsonVO包装的更新结果;
     * @param enterpriseDomainDTO 带有域名信息
     * @return 更新结果
     */
    JsonVO<String> updateDomain(EnterpriseDomainDTO enterpriseDomainDTO);


    /**
     * 接口功能：更新站点描述
     * <p>按企业ID更新站点描述，内容为富文本 HTML，用于企业站点首页展示</p>
     * 典型的分层配合：入参 EnterpriseWebsiteDTO，返回 JsonVO包装的更新结果;
     * @param enterpriseWebsiteDTO 带有企业ID与站点描述
     * @return 更新结果
     */
    JsonVO<String> updateWebsite(EnterpriseWebsiteDTO enterpriseWebsiteDTO);

    /**
     * 接口功能：获取企业信息
     * <p>按企业ID查询，返回企业名称、简称、联系人、地区、资质证照、站点信息与启停用状态等完整字段</p>
     * @param enterpriseId 企业ID
     * @return 企业信息
     */
    JsonVO<EnterpriseVO> queryEnterprise(Long enterpriseId);

    /**
     * 接口功能：更新企业信息
     * <p>按企业ID更新企业基础信息，包含企业名称/简称、Logo、统一社会信用代码、联系人、地区、证照、站点信息与启停用状态</p>
     * @param enterpriseUpdateDTO 企业信息修改数据
     * @return 更新结果
     */
    JsonVO<String> updateEnterprise(EnterpriseUpdateDTO enterpriseUpdateDTO);
}
