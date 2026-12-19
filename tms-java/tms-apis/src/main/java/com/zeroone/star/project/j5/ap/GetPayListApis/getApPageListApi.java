package com.zeroone.star.project.j5.ap.GetPayListApis;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.GetApPageListVO;

public interface getApPageListApi {
    /**
     * 分页获取付款单列表
     * @param query 分页查询参数
     * @return 付款单列表
     */
    JsonVO<PageDTO<GetApPageListVO>> getApPageList(GetApPageListQuery query);
}
