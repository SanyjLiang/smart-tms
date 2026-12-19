package com.zeroone.star.bizoffice.service.enterprise.baseinfo.impl;

import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.enterprise.baseinfo.OaEnterpriseDO;
import com.zeroone.star.bizoffice.mapper.enterprise.baseinfo.EnterpriseBaseInfoMapper;
import com.zeroone.star.bizoffice.service.enterprise.baseinfo.IEnterpriseBaseInfoService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.baseinfo.EnterpriseUpdateDTO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.beseinfo.EnterpriseVO;
import jakarta.annotation.Resource;
import org.springframework.beans.BeanUtils;
import org.springframework.stereotype.Service;

/**
 * <p>
 * 描述：企业基础信息 服务实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 读者
 * @version 1.0.0
 */
@Service
public class EnterpriseBaseInfoServiceImpl extends ServiceImpl<EnterpriseBaseInfoMapper, OaEnterpriseDO>
        implements IEnterpriseBaseInfoService {

    @Resource
    private MsEnterpriseBaseInfoMapper msEnterpriseBaseInfoMapper;

    /**
     * 查询企业基础信息
     *
     * @param enterpriseId 企业ID
     * @return 企业基础信息，不存在时返回 null
     */
    @Override
    public EnterpriseVO queryEnterprise(Long enterpriseId) {
        return msEnterpriseBaseInfoMapper.oaEnterpriseDOToEnterpriseVO(getById(enterpriseId));
    }

    /**
     * 更新企业基础信息
     *
     * @param enterpriseUpdateDTO 企业信息修改数据
     * @return 是否更新成功
     */
    @Override
    public boolean updateEnterprise(EnterpriseUpdateDTO enterpriseUpdateDTO) {
        OaEnterpriseDO enterprise = new OaEnterpriseDO();
        BeanUtils.copyProperties(enterpriseUpdateDTO, enterprise);
        return updateById(enterprise);
    }
}
