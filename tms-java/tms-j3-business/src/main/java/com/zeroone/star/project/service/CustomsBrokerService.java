package com.zeroone.star.project.service;

import com.baomidou.mybatisplus.extension.service.IService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerAddDTO;
import com.zeroone.star.project.dto.j3.customsbroker.CustomsBrokerDTO;
import com.zeroone.star.project.entity.CustomsBrokerDo;
import com.zeroone.star.project.query.j3.customsbroker.CustomsBrokerQuery;
import com.zeroone.star.project.vo.j3.customsbroker.CustomsBrokerVO;


import java.util.List;
/**
 * 报关行服务接口
 * author: 祝鸣泽
 */
public interface CustomsBrokerService extends IService<CustomsBrokerDo> {
    /**
     * 获取报关行列表（条件 + 分页）
     */
    PageDTO<CustomsBrokerVO> queryCustomsBrokerList(CustomsBrokerQuery query);

    /**
     * 新增报关行
     */
    Long addCustomsBroker(CustomsBrokerAddDTO dto);

    /**
     * 修改报关行
     * @param dto 修改报关行请求参数
     * @return 修改报关行响应参数
     * author: 祝鸣泽
     */
   Long modifyCustomsBroker(CustomsBrokerDTO dto);

    /**
     * 删除报关行
     * @param ids 要删除的报关行编号
     * @return 删除报关行响应参数
     * author: 祝鸣泽
     */
    List<Long> removeCustomsBroker( List<Long> ids);

}
