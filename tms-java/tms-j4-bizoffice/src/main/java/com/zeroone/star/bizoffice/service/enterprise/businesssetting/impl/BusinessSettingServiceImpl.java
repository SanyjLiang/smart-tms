package com.zeroone.star.bizoffice.service.enterprise.businesssetting.impl;

import com.zeroone.star.bizoffice.entity.enterprise.businesssetting.OaEnterpriseBusinessSettingDO;
import com.zeroone.star.bizoffice.mapper.enterprise.businesssetting.BusinessSettingMapper;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.enterprise.businesssetting.IBusinessSettingService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting.BusinessSettingUpdateDTO;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting.BusinessSettingQuery;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingVO;
import lombok.RequiredArgsConstructor;
import org.springframework.beans.BeanUtils;
import org.springframework.http.HttpStatus;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.server.ResponseStatusException;

import java.time.LocalDateTime;

/**
 * <p>
 * 描述：企业业务设置查询与保存服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@Service
@RequiredArgsConstructor
public class BusinessSettingServiceImpl implements IBusinessSettingService {

    private final BusinessSettingMapper businessSettingMapper;
    private final EnterpriseAccessService enterpriseAccessService;

    @Override
    @Transactional(readOnly = true)
    public BusinessSettingVO getBusinessSetting(BusinessSettingQuery query) {
        if (query == null || !StringUtils.hasText(query.getSettingKey()) || query.getSettingKey().length() > 255) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务设置key不能为空且最多255个字符");
        }
        Long enterpriseId = enterpriseAccessService.checkEnterprise(query.getEnterpriseId());
        var settings = businessSettingMapper.selectByEnterpriseAndKey(enterpriseId, query.getSettingKey());
        if (settings.isEmpty()) {
            return null;
        }
        if (settings.size() > 1) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "同一企业存在重复的业务设置key，请先整理配置");
        }
        BusinessSettingVO vo = new BusinessSettingVO();
        BeanUtils.copyProperties(settings.get(0), vo);
        return vo;
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public boolean saveBusinessSetting(BusinessSettingUpdateDTO dto) {
        if (dto == null) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务设置内容不能为空");
        }
        String settingKey = dto.getSettingKey();
        if (!StringUtils.hasText(settingKey) || settingKey.length() > 255) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务设置key不能为空且最多255个字符");
        }
        if (dto.getSettingValue() == null) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务设置内容不能为null，清空内容请传空字符串");
        }
        if (dto.getSettingName() != null && dto.getSettingName().length() > 255) {
            throw new ResponseStatusException(HttpStatus.BAD_REQUEST, "业务设置名称最多255个字符");
        }
        Long enterpriseId = enterpriseAccessService.checkEnterprise(dto.getEnterpriseId());

        var settings = businessSettingMapper.selectByEnterpriseAndKey(enterpriseId, settingKey);
        if (settings.size() > 1) {
            throw new ResponseStatusException(HttpStatus.CONFLICT, "同一企业存在重复的业务设置key，请先整理配置");
        }
        if (settings.isEmpty()) {
            return insertSetting(dto, enterpriseId, settingKey);
        }
        return updateSetting(dto, settings.get(0));
    }

    private boolean insertSetting(BusinessSettingUpdateDTO dto, Long enterpriseId, String settingKey) {
        OaEnterpriseBusinessSettingDO setting = new OaEnterpriseBusinessSettingDO();
        setting.setEnterpriseId(enterpriseId);
        setting.setSettingKey(settingKey);
        setting.setSettingName(StringUtils.hasText(dto.getSettingName()) ? dto.getSettingName() : settingKey);
        setting.setSettingValue(dto.getSettingValue());
        LocalDateTime now = LocalDateTime.now();
        setting.setCreateTime(now);
        setting.setUpdateTime(now);
        return businessSettingMapper.insert(setting) > 0;
    }

    private boolean updateSetting(BusinessSettingUpdateDTO dto, OaEnterpriseBusinessSettingDO existing) {
        existing.setSettingValue(dto.getSettingValue());
        if (StringUtils.hasText(dto.getSettingName())) {
            existing.setSettingName(dto.getSettingName());
        }
        existing.setUpdateTime(LocalDateTime.now());
        return businessSettingMapper.updateById(existing) > 0;
    }
}
