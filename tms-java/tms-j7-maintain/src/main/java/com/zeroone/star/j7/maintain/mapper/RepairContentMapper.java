package com.zeroone.star.j7.maintain.mapper;

import com.baomidou.mybatisplus.core.mapper.BaseMapper;
import com.zeroone.star.j7.maintain.entity.RepairContent;
import com.zeroone.star.project.vo.j7.maintain.RepairContentVO;
import org.apache.ibatis.annotations.Param;

import java.util.Collection;
import java.util.List;

/**
 * <p>
 * 描述：维修内容 Mapper 接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author 啵挨白
 * @version 1.0.0
 */
public interface RepairContentMapper extends BaseMapper<RepairContent> {

    /**
     * 按维修ID批量查询维修内容
     * @param repairIds 维修ID集合，不能为空
     * @return 维修内容列表
     */
    List<RepairContentVO> selectListByRepairIds(@Param("repairIds") Collection<Long> repairIds);
}
