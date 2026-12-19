package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.yard.YardAddDTO;
import com.zeroone.star.project.dto.j3.yard.YardDTO;
import com.zeroone.star.project.entity.YardDO;
import com.zeroone.star.project.query.j3.yard.YardQuery;
import com.zeroone.star.project.vo.j3.yard.YardNameVO;
import com.zeroone.star.project.vo.j3.yard.YardVO;

import java.util.List;

/**
 * <p>
 * 堆场 服务接口
 * </p>
 * @author zhaoyixi
 * @since 2026-11-24
 */
public interface IYardService extends IService<YardDO> {

    /**
     * 获取堆场名称列表（仅未删除、未禁用的堆场）
     *
     * @return 堆场编号、名称、编码
     */
    List<YardNameVO> listNames();

    /**
     * 条件分页查询堆场列表
     *
     * @param query 查询条件
     * @return 分页数据
     */
    PageDTO<YardVO> pageList(YardQuery query);

    /**
     * 新增堆场
     *
     * @param dto 新增参数
     * @return 新增堆场编号
     */
    Long addYard(YardAddDTO dto);

    /**
     * 修改堆场
     *
     * @param dto 修改参数
     * @return 修改堆场编号
     */
    Long modifyYard(YardDTO dto);

    /**
     * 批量删除堆场（逻辑删除）
     *
     * @param ids 堆场编号集合
     * @return 删除成功的编号列表
     */
    List<Long> removeYards(List<Long> ids);
}