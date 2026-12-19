package com.zeroone.star.j7.maintain.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceAddDTO;
import com.zeroone.star.project.dto.j7.maintain.MaintenanceDTO;
import com.zeroone.star.project.query.j7.maintain.MaintenanceQuery;
import com.zeroone.star.project.vo.j7.maintain.MaintenanceVO;
import jakarta.validation.Valid;

public interface MaintenanceService {
    PageDTO<MaintenanceVO> listMaintenance(@Valid MaintenanceQuery query);

    Long addMaintenance(MaintenanceAddDTO addDTO);

    Long modifyMaintenance(MaintenanceDTO maintenanceDTO);

    Long removeMaintenance(Long maintenanceId);
}
