package com.zeroone.star.j7.maintain.service.impl;

import com.alibaba.nacos.api.model.Page;
import com.zeroone.star.j7.maintain.mapper.MaintenanceMapper;
import com.zeroone.star.j7.maintain.service.MaintenanceService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceDTO;
import com.zeroone.star.project.query.j7.maintain.MaintenanceQuery;
import com.zeroone.star.project.vo.j7.maintain.MaintenanceVO;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
/**
 * <p>
 * 描述：汽车保养实现类
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author
 * @version 1.0.0
 */
@Service
public class MaintenanceServiceImpl implements MaintenanceService {
    @Autowired
    private MaintenanceMapper baseMapper;
    @Override
    public PageDTO<MaintenanceVO> listMaintenance(MaintenanceQuery query) {
        return null;
    }

    @Override
    public Long addMaintenance(MaintenanceAddDTO addDTO) {
        return 0L;
    }

    @Override
    public Long modifyMaintenance(MaintenanceDTO maintenanceDTO) {
        return 0L;
    }

    @Override
    public Long removeMaintenance(Long maintenanceId) {
        return 0L;
    }
}
