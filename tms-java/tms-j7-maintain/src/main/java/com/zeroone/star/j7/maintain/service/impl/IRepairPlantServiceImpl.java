package com.zeroone.star.j7.maintain.service.impl;

import cn.hutool.core.bean.BeanUtil;
import com.github.pagehelper.Page;
import com.github.pagehelper.PageHelper;
import com.zeroone.star.j7.maintain.mapper.RepairPlateMapper;
import com.zeroone.star.j7.maintain.service.IRepairPlantService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j7.maintain.QueryRepairPlantDTO;
import com.zeroone.star.project.dto.j7.maintain.repairPlantDTO;
import com.zeroone.star.project.vo.j7.maintain.repairPlantVO;
import jakarta.annotation.Resource;
import org.springframework.stereotype.Service;

import java.time.LocalDateTime;


/**
 * <p>
 * 描述：维修地点服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Service
public class IRepairPlantServiceImpl implements IRepairPlantService {

    /**
     * 未登录时的兜底操作人名称
     */
    private static final String FALLBACK_USER = "系统";

    @Resource
    private RepairPlateMapper repairPlateMapper;

    @Resource
    UserHolder userHolder;

    @Override
    public PageDTO<repairPlantVO> listReview(QueryRepairPlantDTO query) {
        // 分页参数为空时给默认值，避免 PageHelper.startPage 拆箱 NPE
        int pageNum = query.getPageNum() == null || query.getPageNum() < 1 ? 1 : query.getPageNum();
        int pageSize = query.getPageSize() == null || query.getPageSize() < 1 ? 10 : query.getPageSize();
        PageHelper.startPage(pageNum, pageSize);
        Page<repairPlantVO> page = repairPlateMapper.PageQuery(query);
        PageDTO<repairPlantVO> pageDTO = new PageDTO<>();
        pageDTO.setPageIndex((long) page.getPageNum());
        pageDTO.setPageSize((long) page.getPageSize());
        pageDTO.setTotal(page.getTotal());
        pageDTO.setPages((long) page.getPages());
        pageDTO.setRows(page.getResult());
        return pageDTO;
    }

    @Override
    public Long addRepairPlant(repairPlantDTO repairPlantDTO) {
        UserDTO currentUser = currentUser();
        repairPlantVO repairplantVO = BeanUtil.copyProperties(repairPlantDTO, repairPlantVO.class);
        repairplantVO.setCreateUserName(currentUser.getUsername());
        repairplantVO.setUpdateUserName(currentUser.getUsername());
        repairplantVO.setCreateTime(LocalDateTime.now());
        repairplantVO.setUpdateTime(LocalDateTime.now());
        repairPlateMapper.addRepairPlate(repairplantVO);
        return repairplantVO.getRepairPlantId();
    }

    @Override
    public Long modifyRepairPlant(repairPlantDTO repairplantDTO) {
        Long repairPlantId = repairplantDTO.getRepairPlantId();
        repairPlantVO plantVO = repairPlateMapper.getById(repairPlantId);
        if (plantVO == null) {
            throw new IllegalArgumentException("维修地点不存在或已删除");
        }
        repairPlateMapper.modifyById(repairPlantId, repairplantDTO);
        return repairPlantId;
    }

    @Override
    public Long deleteRepairPlant(Long id) {
        if (id == null) {
            throw new IllegalArgumentException("维修地点id不能为空");
        }
        repairPlantVO exists = repairPlateMapper.getById(id);
        if (exists == null) {
            throw new IllegalArgumentException("维修地点不存在或已删除");
        }
        UserDTO currentUser = currentUser();
        LocalDateTime now = LocalDateTime.now();
        repairPlateMapper.deleteById(id, currentUser, now);
        return id;
    }

    /**
     * 获取当前用户；未登录时使用兜底账号，保证本地直连调试可用
     */
    private UserDTO currentUser() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || user.getUsername() == null) {
            return UserDTO.builder().id("0").username(FALLBACK_USER).build();
        }
        return user;
    }
}
