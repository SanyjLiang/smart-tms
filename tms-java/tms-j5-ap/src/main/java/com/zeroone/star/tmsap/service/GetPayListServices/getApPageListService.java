package com.zeroone.star.tmsap.service.GetPayListServices;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.query.j5.ap.GetApPageListQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j5.ap.GetApPageListVO;

import java.util.List;

public interface getApPageListService {
    PageDTO<GetApPageListVO> getApPageList(GetApPageListQuery query);
}