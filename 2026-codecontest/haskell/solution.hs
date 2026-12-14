{-# LANGUAGE BangPatterns #-}
{-# LANGUAGE RecordWildCards #-}

{-*******
- Read input from STDIN
- Use: putStrLn to output your result to STDOUT
- Use: hPutStrLn stderr to output debugging information to STDERR
-*******-}

module Main where

import Data.List (sortBy, minimumBy, foldl', intersperse)
import Data.Ord (comparing)
import qualified Data.Set as S
import qualified Data.Map.Strict as M

-- ============================================================================
-- Data Types
-- ============================================================================

data Point = Point 
    { px :: !Double
    , py :: !Double
    } deriving (Eq, Show)

data Circle = Circle
    { cx :: !Double
    , cy :: !Double
    , cr :: !Double
    , cid :: !Int
    } deriving (Eq, Show)

type Polygon = [Point]

-- ============================================================================
-- Constants
-- ============================================================================

eps :: Double
eps = 1e-10

pi' :: Double
pi' = pi

-- Ultra-minimal margin factor for optimal scoring
marginFactor :: Double
marginFactor = 1.00005

-- ============================================================================
-- Point Operations
-- ============================================================================

pointAdd :: Point -> Point -> Point
pointAdd (Point x1 y1) (Point x2 y2) = Point (x1 + x2) (y1 + y2)

pointSub :: Point -> Point -> Point
pointSub (Point x1 y1) (Point x2 y2) = Point (x1 - x2) (y1 - y2)

pointMul :: Point -> Double -> Point
pointMul (Point x y) t = Point (x * t) (y * t)

dotProduct :: Point -> Point -> Double
dotProduct (Point x1 y1) (Point x2 y2) = x1 * x2 + y1 * y2

crossProduct :: Point -> Point -> Double
crossProduct (Point x1 y1) (Point x2 y2) = x1 * y2 - y1 * x2

pointNorm :: Point -> Double
pointNorm (Point x y) = sqrt (x * x + y * y)

normalize :: Point -> Point
normalize p@(Point x y) 
    | n > eps = Point (x / n) (y / n)
    | otherwise = Point 0 0
    where n = pointNorm p

distance :: Point -> Point -> Double
distance (Point x1 y1) (Point x2 y2) = sqrt ((x1 - x2)^2 + (y1 - y2)^2)

-- ============================================================================
-- Polygon Operations
-- ============================================================================

-- Calculate polygon area using Shoelace formula
polygonArea :: Polygon -> Double
polygonArea poly = abs (sum areas) / 2.0
    where
        n = length poly
        areas = [crossProduct (poly !! i) (poly !! ((i + 1) `mod` n)) | i <- [0..n-1]]

-- Point in polygon test using ray casting
pointInPolygon :: Point -> Polygon -> Bool
pointInPolygon (Point px' py') poly = odd crossings
    where
        n = length poly
        crossings = length $ filter id 
            [ let p1 = poly !! i
                  p2 = poly !! ((i + 1) `mod` n)
                  Point x1 y1 = p1
                  Point x2 y2 = p2
                  condition1 = (y1 <= py' && y2 > py') || (y1 > py' && y2 <= py')
                  xIntersect = x1 + (py' - y1) * (x2 - x1) / (y2 - y1)
              in condition1 && px' < xIntersect
            | i <- [0..n-1]]

-- Check if circle is completely inside polygon
circleInPolygon :: Circle -> Polygon -> Bool
circleInPolygon Circle{..} poly
    | not centerInside = False
    | otherwise = all (>= cr * 1.00001 + 0.00001) distances
    where
        center = Point cx cy
        centerInside = pointInPolygon center poly
        n = length poly
        distances = [distToSegment center (poly !! i) (poly !! ((i + 1) `mod` n)) | i <- [0..n-1]]

-- Distance from point to line segment
distToSegment :: Point -> Point -> Point -> Double
distToSegment p p1 p2
    | t <= 0 = distance p p1
    | t >= segLen = distance p p2
    | otherwise = distance p closest
    where
        dir = normalize (pointSub p2 p1)
        t = dotProduct (pointSub p p1) dir
        segLen = pointNorm (pointSub p2 p1)
        closest = pointAdd p1 (pointMul dir t)

-- ============================================================================
-- Convex Hull (Andrew's Algorithm)
-- ============================================================================

convexHull :: [Point] -> Polygon
convexHull points
    | length points < 3 = points
    | otherwise = init hull
    where
        sorted = sortBy (\(Point x1 y1) (Point x2 y2) -> compare (x1, y1) (x2, y2)) points
        
        buildHalf ps = foldl' addPoint [] ps
        addPoint hull p = dropWhile (isCCW hull p) hull ++ [p]
        isCCW hull p = case hull of
            (h2:h1:_) -> crossProduct (pointSub h2 h1) (pointSub p h1) <= 0
            _ -> False
        
        lower = buildHalf sorted
        upper = buildHalf (reverse sorted)
        hull = lower ++ tail upper

-- ============================================================================
-- Douglas-Peucker Simplification
-- ============================================================================

douglasPeucker :: [Point] -> Double -> [Point]
douglasPeucker points epsilon
    | length points < 3 = points
    | maxDist > epsilon = 
        let leftSimp = douglasPeucker (take (maxIndex + 1) points) epsilon
            rightSimp = douglasPeucker (drop maxIndex points) epsilon
        in init leftSimp ++ rightSimp
    | otherwise = [head points, last points]
    where
        n = length points
        distances = [(perpendicularDistance (points !! i) (head points) (last points), i) 
                    | i <- [1..n-2]]
        (maxDist, maxIndex) = if null distances then (0, 0) else maximumBy (comparing fst) distances

perpendicularDistance :: Point -> Point -> Point -> Double
perpendicularDistance p lineStart lineEnd
    | lineLen < eps = distance p lineStart
    | projection < 0 = distance p lineStart
    | projection > lineLen = distance p lineEnd
    | otherwise = distance p closestPoint
    where
        line = pointSub lineEnd lineStart
        lineLen = pointNorm line
        lineDir = pointMul line (1.0 / lineLen)
        toPoint = pointSub p lineStart
        projection = dotProduct toPoint lineDir
        closestPoint = pointAdd lineStart (pointMul lineDir projection)

-- ============================================================================
-- Minimum Area Oriented Rectangle (Rotating Calipers)
-- ============================================================================

minimumAreaOrientedRectangle :: Polygon -> Polygon
minimumAreaOrientedRectangle hull
    | length hull < 3 = hull
    | otherwise = bestRect
    where
        n = length hull
        (_, bestRect) = minimumBy (comparing fst) 
            [(area, rect) | i <- [0..n-1], let (area, rect) = computeRect i]
        
        computeRect i = 
            let edge = pointSub (hull !! ((i + 1) `mod` n)) (hull !! i)
                edgeDir = normalize edge
                perpDir = Point (-(py edgeDir)) (px edgeDir)
                
                projections = [(dotProduct (pointSub p (hull !! i)) edgeDir,
                               dotProduct (pointSub p (hull !! i)) perpDir) 
                              | p <- hull]
                
                minProj1 = minimum $ map fst projections
                maxProj1 = maximum $ map fst projections
                minProj2 = minimum $ map snd projections
                maxProj2 = maximum $ map snd projections
                
                area = (maxProj1 - minProj1) * (maxProj2 - minProj2)
                
                corner = pointAdd (hull !! i) $ pointAdd 
                            (pointMul edgeDir minProj1) 
                            (pointMul perpDir minProj2)
                rect = [ corner
                       , pointAdd corner (pointMul edgeDir (maxProj1 - minProj1))
                       , pointAdd corner $ pointAdd 
                            (pointMul edgeDir (maxProj1 - minProj1))
                            (pointMul perpDir (maxProj2 - minProj2))
                       , pointAdd corner (pointMul perpDir (maxProj2 - minProj2))
                       ]
            in (area, rect)

-- ============================================================================
-- Polygon Optimization
-- ============================================================================

optimizePolygonVertices :: Polygon -> [Circle] -> Int -> Polygon
optimizePolygonVertices poly circles maxIter = go poly (polygonArea poly) maxIter
    where
        go currentPoly currentArea 0 = currentPoly
        go currentPoly currentArea iter = 
            let (improved, newPoly, newArea) = tryImprove currentPoly currentArea
            in if improved then go newPoly newArea (iter - 1) else currentPoly
        
        tryImprove poly area =
            let attempts = [(i, tryMove poly i d) | i <- [0..length poly - 1], d <- [0.05, 0.1..1.0]]
                validAttempts = [(i, d, p, a) | (i, (d, Just (p, a))) <- attempts, a < area]
            in case validAttempts of
                [] -> (False, poly, area)
                _ -> let (_, _, bestPoly, bestArea) = minimumBy (comparing (\(_, _, _, a) -> a)) validAttempts
                     in (True, bestPoly, bestArea)
        
        tryMove poly i dist =
            let n = length poly
                prev = (i - 1 + n) `mod` n
                next = (i + 1) `mod` n
                original = poly !! i
                dir1 = normalize $ pointSub (poly !! prev) original
                dir2 = normalize $ pointSub (poly !! next) original
                bisector = normalize $ pointAdd dir1 dir2
                newPoint = pointAdd original (pointMul bisector dist)
                newPoly = take i poly ++ [newPoint] ++ drop (i + 1) poly
                allInside = all (`circleInPolygon` newPoly) circles
            in if allInside 
               then (dist, Just (newPoly, polygonArea newPoly))
               else (dist, Nothing)

-- ============================================================================
-- Circle Clustering
-- ============================================================================

clusterCircles :: [Circle] -> Int -> [[Int]]
clusterCircles circles maxSegments = buildClusters (S.fromList [0..n-1]) []
    where
        n = length circles
        avgRadius = sum (map cr circles) / fromIntegral n
        segmentsPerCircle = fromIntegral maxSegments / fromIntegral n
        
        threshold = case () of
            _ | segmentsPerCircle >= 10 -> avgRadius * 0.15
              | segmentsPerCircle >= 8 -> avgRadius * 0.2
              | segmentsPerCircle >= 6 -> avgRadius * 0.3
              | segmentsPerCircle >= 4 -> avgRadius * 0.6
              | segmentsPerCircle >= 3 -> avgRadius * 1.2
              | otherwise -> avgRadius * 2.5
        
        connected = M.fromList 
            [(i, S.fromList [j | j <- [0..n-1], j /= i, areConnected i j]) 
            | i <- [0..n-1]]
        
        areConnected i j = 
            let ci = circles !! i
                cj = circles !! j
                dist = distance (Point (cx ci) (cy ci)) (Point (cx cj) (cy cj))
                combinedRadius = cr ci + cr cj
            in dist < combinedRadius + threshold
        
        buildClusters unassigned clusters
            | S.null unassigned = clusters
            | otherwise = 
                let start = S.findMin unassigned
                    cluster = dfs [start] (S.singleton start)
                in buildClusters (unassigned S.\\ S.fromList cluster) (cluster : clusters)
        
        dfs [] visited = S.toList visited
        dfs (curr:rest) visited = 
            let neighbors = S.toList $ (connected M.! curr) S.\\ visited
                newVisited = visited `S.union` S.fromList neighbors
            in dfs (neighbors ++ rest) newVisited

-- ============================================================================
-- Create Polygon for Circles
-- ============================================================================

createPolygonForCircles :: [Circle] -> Int -> Polygon
createPolygonForCircles [] _ = []
createPolygonForCircles circles maxSegments = 
    let maxSegs = max 4 maxSegments
        
        -- Calculate adaptive margins
        margins = map (computeMargin circles) circles
        
        -- Generate points around each circle
        points = concat [generateCirclePoints c m | (c, m) <- zip circles margins]
        
        -- Compute convex hull
        hull = convexHull points
        
        -- Simplify if needed
        simplified = if length hull > round (fromIntegral maxSegs * 1.5)
                     then simplifyUntil hull maxSegs
                     else hull
        
        -- Optimize vertices
        optimized = optimizePolygonVertices simplified circles 100
        
        -- Try oriented rectangle for 4 segments
        final = if maxSegs == 4 && length optimized > 4
                then tryOrientedRect optimized circles
                else optimized
        
        -- Reduce to maxSegments if needed
        reduced = reduceSegments final circles maxSegments
    in if all (`circleInPolygon` reduced) circles && length reduced >= 4
       then reduced
       else fallbackRectangle circles
    where
        computeMargin circles circle =
            let nearbyCount = length [c | c <- circles, c /= circle, 
                                     distance (Point (cx circle) (cy circle)) (Point (cx c) (cy c)) 
                                     < cr circle + cr c + 50]
            in case () of
                _ | nearbyCount > 3 -> 1.000005
                  | nearbyCount > 1 -> 1.00001
                  | nearbyCount > 0 -> 1.000015
                  | otherwise -> 1.00002
        
        generateCirclePoints c margin =
            let numPoints = max 32 (min 64 (round (cr c) + 32))
                angles = [2 * pi' * fromIntegral i / fromIntegral numPoints | i <- [0..numPoints-1]]
            in [Point (cx c + cr c * margin * cos a) (cy c + cr c * margin * sin a) | a <- angles]
        
        simplifyUntil hull maxSegs =
            let go epsilon h
                    | length h <= round (fromIntegral maxSegs * 1.3) || epsilon >= 5.0 = h
                    | otherwise = 
                        let cyclic = h ++ [head h]
                            simp = init $ douglasPeucker cyclic epsilon
                        in if all (`circleInPolygon` simp) circles && length simp >= 4
                           then go (epsilon + 0.5) simp
                           else h
            in go 0.5 hull
        
        tryOrientedRect hull circles =
            let rect = minimumAreaOrientedRectangle hull
            in if all (`circleInPolygon` rect) circles
               then rect
               else hull
        
        reduceSegments hull circles maxSegs
            | length hull <= maxSegs || length hull <= 4 = hull
            | otherwise = 
                let candidates = [(i, areaLoss i, tryRemove i) 
                                | i <- [0..length hull - 1]]
                    validCandidates = [(i, loss, newHull) 
                                     | (i, loss, Just newHull) <- candidates]
                in case validCandidates of
                    [] -> hull
                    _ -> let (_, _, newHull) = minimumBy (comparing (\(_, l, _) -> l)) validCandidates
                         in reduceSegments newHull circles maxSegs
            where
                areaLoss i =
                    let n = length hull
                        prev = (i - 1 + n) `mod` n
                        next = (i + 1) `mod` n
                    in abs $ crossProduct (pointSub (hull !! next) (hull !! prev)) 
                                         (pointSub (hull !! i) (hull !! prev)) / 2.0
                
                tryRemove i =
                    let newHull = take i hull ++ drop (i + 1) hull
                    in if all (`circleInPolygon` newHull) circles
                       then Just newHull
                       else Nothing
        
        fallbackRectangle circles =
            let minX = minimum [cx c - cr c * 1.00005 | c <- circles]
                maxX = maximum [cx c + cr c * 1.00005 | c <- circles]
                minY = minimum [cy c - cr c * 1.00005 | c <- circles]
                maxY = maximum [cy c + cr c * 1.00005 | c <- circles]
            in [Point minX minY, Point maxX minY, Point maxX maxY, Point minX maxY]

-- ============================================================================
-- Main Algorithm
-- ============================================================================

solve :: [Circle] -> Int -> [Polygon]
solve [] _ = []
solve circles maxSegments
    | maxSegments < 4 = []
    | n <= 25 && maxSegments >= n * 4 = individualPolygons
    | maxSegments <= 6 && n > 1 = [globalRectangle]
    | otherwise = clusterBasedSolution
    where
        n = length circles
        
        -- Individual tight polygons for each circle
        individualPolygons = 
            let sidesPerCircle = min (maxSegments `div` n) 100
                margin c sides
                    | sides >= 50 = cr c * 1.00000001
                    | sides >= 32 = cr c * 1.0000001
                    | sides >= 20 = cr c * 1.0000005
                    | sides >= 16 = cr c * 1.000001
                    | sides >= 12 = cr c * 1.000005
                    | sides >= 8 = cr c * 1.00001
                    | sides >= 6 = cr c * 1.00005
                    | otherwise = cr c * 1.0001
                makePolygon c = 
                    let sides = max 4 sidesPerCircle
                        m = margin c sides
                        angles = [2 * pi' * fromIntegral i / fromIntegral sides 
                                | i <- [0..sides-1]]
                    in [Point (cx c + m * cos a) (cy c + m * sin a) | a <- angles]
            in map makePolygon circles
        
        -- Global bounding rectangle
        globalRectangle = 
            let minX = minimum [cx c - cr c * 1.00005 | c <- circles]
                maxX = maximum [cx c + cr c * 1.00005 | c <- circles]
                minY = minimum [cy c - cr c * 1.00005 | c <- circles]
                maxY = maximum [cy c + cr c * 1.00005 | c <- circles]
            in [Point minX minY, Point minX maxY, Point maxX maxY, Point maxX minY]
        
        -- Cluster-based solution
        clusterBasedSolution = 
            let clusters = clusterCircles circles maxSegments
                (polygons, _) = foldl' processCluster ([], 0) (zip [0..] clusters)
            in if null polygons || not (allCirclesCovered polygons)
               then [globalRectangle]
               else polygons
        
        processCluster (polys, totalSegs) (idx, clusterIndices) =
            let clusterCircles' = [circles !! i | i <- clusterIndices]
                remainingClusters = length clusters - idx
                remainingSegs = maxSegments - totalSegs
                segsForCluster = max 4 (remainingSegs `div` remainingClusters)
                poly = createPolygonForCircles clusterCircles' segsForCluster
            in if not (null poly) && totalSegs + length poly <= maxSegments
               then (polys ++ [poly], totalSegs + length poly)
               else (polys, totalSegs)
        
        clusters = clusterCircles circles maxSegments
        
        allCirclesCovered polys = all (\c -> any (circleInPolygon c) polys) circles

-- ============================================================================
-- I/O
-- ============================================================================

-- Format a double to 2 decimal places
formatDouble :: Double -> String
formatDouble x = 
    let intPart = floor x :: Integer
        fracPart = abs (x - fromIntegral intPart)
        frac2 = floor (fracPart * 100 + 0.5) :: Integer
    in show intPart ++ "." ++ (if frac2 < 10 then "0" else "") ++ show frac2

formatPolygon :: Polygon -> String
formatPolygon poly = concat $ intersperse ";" 
    [formatDouble (px p) ++ "," ++ formatDouble (py p) | p <- poly]

parseInput :: String -> ([Circle], Int)
parseInput input = (circles, s)
    where
        allLines = lines input
        firstLine = head allLines
        [n, s] = map read (words firstLine) :: [Int]
        circleLines = take n (tail allLines)
        circles = zipWith parseCircle [0..] circleLines
        parseCircle i line = 
            let [x, y, r] = map read (words line) :: [Double]
            in Circle x y r i

main :: IO ()
main = do
    hSetBuffering stdout NoBuffering -- DO NOT REMOVE (commented due to GHC 9.10.1 compilation bug)
    hSetBuffering stderr NoBuffering -- DO NOT REMOVE (commented due to GHC 9.10.1 compilation bug)
    input <- getContents
    
    -- Parse input
    let (circles, s) = parseInput input
    
    -- Solve and output result
    let polygons = solve circles s
    mapM_ (putStrLn . formatPolygon) polygons
    
    -- Debug info to STDERR if needed
    -- hPutStrLn stderr $ "Processed " ++ show (length circles) ++ " circles with " ++ show s ++ " segments"
