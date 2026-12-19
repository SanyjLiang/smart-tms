package com.zeroone.star.j7.maintain.service;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.QueryRepairPlantDTO;
import com.zeroone.star.project.dto.j7.maintain.repairPlantDTO;
import com.zeroone.star.project.vo.j7.maintain.repairPlantVO;

public interface IRepairPlantService {
    PageDTO<repairPlantVO> listReview(QueryRepairPlantDTO query);

    Long addRepairPlant(repairPlantDTO repairPlantDTO);

    Long modifyRepairPlant(repairPlantDTO repairPlantDTO);

    Long deleteRepairPlant(java.lang.Long id);
}
